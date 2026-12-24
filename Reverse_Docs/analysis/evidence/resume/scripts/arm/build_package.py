#!/usr/bin/env python3
import json
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent
OUT = ROOT.parent / "outbox" / "A1"
sys.path.insert(0, str(ROOT))
from collect_native import PHASE1, PHASE2

INFO = {
    "GetFilePakFromManager": ("ResManager::GetFilePak", "filepak", "Returns manager+0x28, the embedded s3dFilePak.", "add #0x28 and return"),
    "OpenGameResourceArchive": ("ResManager::OpenGameResourceArchive", "filepak", "Calls Open(manager+0x28,fileName,0); native return type is void and the open status is discarded.", "third argument zero; tail call to S3dFilePak_Open"),
    "S3dFilePak_Ctor": ("s3dFilePak::s3dFilePak", "filepak", "Constructs base/file/log; initializes allocationBase=0, entryCount=0, selectedEntryIndex=-1. Other archive state is not initialized here.", "member constructors and offsets; vtable address point 0x00146620"),
    "S3dFilePak_Dtor": ("s3dFilePak::~s3dFilePak", "filepak", "Calls Close, then destroys log, file and base in that order.", "vtable slot 0 at 0x00146620; destructor call chain"),
    "S3dFilePak_DeletingDtor": ("s3dFilePak::DeletingDtor", "filepak", "Repeats Close/member/base destruction and unconditionally calls operator_delete(this).", "vtable slot 1 at 0x00146624; operator_delete call"),
    "S3dFilePak_Open": ("s3dFilePak::Open", "filepak", "Opens rb and gets archive size; streaming reads a signed16 count and count*0x44 table, resident reads the whole archive and closes. Returns 0/3/4/8; streaming allocation/read results are unchecked.", "0x44 stride, mode branches and status constants; caller OpenGameResourceArchive"),
    "S3dFilePak_Close": ("s3dFilePak::Close", "filepak", "Only a non-null allocationBase gates free+file close. Always resets selected index to -1 and count to 0; retains archiveSize/table/mode and other fields.", "allocationBase guard; stores at +0x1c/+0x1e"),
    "S3dFilePak_Select": ("s3dFilePak::Select", "filepak", "Converts UTF-16 to bytewise ASCII and binary-searches case-sensitively. On match, start=base+offset, end=next offset or base+archiveSize, position=start; status 5 means unopened/not found.", "CompareAsciiStrings, 0x44 records and next/final offset branches"),
    "S3dFilePak_Seek": ("s3dFilePak::Seek", "filepak", "Origins 0/1/2 use start/current/end; unsigned clamps include end. No selection returns 5. An invalid origin leaves the old position before clamping and still returns 0.", "three independent origin branches; bcs/bls pointer clamps"),
    "S3dFilePak_Tell": ("s3dFilePak::Tell", "filepak", "Returns currentPosition-selectedEntryStart, or -1 without a selection.", "ldrsh selection check and pointer subtraction"),
    "S3dFilePak_Read": ("s3dFilePak::Read", "filepak", "No selection returns 5. Boundary overrun uses end-current+1; streaming ignores seek/read results and resident copies memory. Position advances by the computed count; success returns 0.", "rsb+add #1 at 0x000a02ac..0x000a02b0; storage-mode callees"),
    "S3dFilePak_GetEntryCount": ("s3dFilePak::GetEntryCount", "filepak", "Returns the sign-extended signed16 entryCount at +0x1c.", "ldrsh +0x1c; matching Open/Close field width"),
    "S3dFilePak_SetEngine": ("s3dFilePak::SetEngine", "filepak", "Propagates engine to embedded file IO, then FilePak base, then log (including its IO through S3dLog_SetEngine).", "vtable slot 2 at 0x00146628; three ordered calls"),
    "ResManager_GetResource": ("ResManager::GetResource", "resmanager", "Types 0..3 select sau/soj/sai/stx and sizes 0x134/0x15c/0x178/0x184. Normalizes directories, searches levels 0..3, promotes only to a lower requested level, constructs/loads/inserts on miss and deletes on load error. Cached type is unchecked.", "four extension strings/xrefs, allocation immediates and cache calls"),
    "ResManager_ClearCache": ("ResManager::ClearCache", "resmanager", "Collects all resource pointers from the selected level, invokes each deleting destructor, then frees nodes and destroys the temporary pointer vector.", "collector call precedes destructor loop and ClearNodes"),
    "ResManager_ReleaseResource": ("ResManager::ReleaseResource", "resmanager", "Null is ignored. Searches levels 0..3 using Resource_GetPath, stops after the first successful removal, and deletes the resource even when no node was found.", "ResourceCache_Remove result controls break only; unconditional deleting-dtor path"),
    "ResManager_Ctor": ("ResManager::ResManager", "resmanager", "Constructs base, four 256-bucket caches at +0x08..+0x25, and embedded FilePak at +0x28; native allocation size is 0x70.", "four ResourceCache_Ctor(0x100) calls; FilePak +0x28; vtable 0x0015d900"),
    "ResManager_Dtor": ("ResManager::~ResManager", "resmanager", "Clears levels 0..3, explicitly Close+Dtors the embedded FilePak, destroys caches in reverse and then the base.", "vtable slot 0 at 0x0015d900; ordered loops/calls"),
    "ResManager_DeletingDtor": ("ResManager::DeletingDtor", "resmanager", "Performs the full manager destruction and then operator_delete(this).", "vtable slot 1 at 0x0015d904; operator_delete tail"),
    "ResourceCache_Ctor": ("ResourceCache::ResourceCache", "cache", "Stores bucketCount and allocates count*0x108 bytes of bucket records; initializes only each record's +0x104 next pointer to null.", "multiply-by-0x108 idiom and +0x104 stores; four manager callers"),
    "ResourceCache_Dtor": ("ResourceCache::~ResourceCache", "cache", "Clears node chains, deletes the bucket array and nulls pBuckets; bucketCount is retained.", "ClearNodes plus operator_delete_array and +0x04 null store"),
    "ResourceCache_Find": ("ResourceCache::Find", "cache", "Hashes key, walks the selected chain, compares from each node base, writes node+0x100 resource to the output pointer and returns 1; miss returns 0.", "wcscmp(node,key) at 0x000e55f4; +0x100/+0x104 loads"),
    "ResourceCache_Remove": ("ResourceCache::Remove", "cache", "Finds a matching node with a bucket/node predecessor, deletes it, links predecessor to returned next and returns 1; miss returns 0.", "wcscmp(node,key), DeleteNode and predecessor +0x104 store"),
    "ResourceCache_Insert": ("ResourceCache::Insert", "cache", "Allocates/zeroes 0x108 bytes and appends. Duplicate checking compares the bucket record's uninitialized key and skips the last actual node. Stores *resource at +0x100 and bucket at node base before copying key to that same base, overwriting the bucket value.", "new/memset 0x108; loop +0x104; str bucket [node,#0] precedes CopyWideString(node,key)"),
    "ResourceCache_ClearNodes": ("ResourceCache::ClearNodes", "cache", "Deletes every chain node in every bucket and explicitly nulls each bucket +0x104 next pointer.", "bucket loop, DeleteNode iteration and +0x104 zero store"),
    "ResourceCache_Hash": ("ResourceCache::Hash", "cache", "Computes wrapping hash=hash*33+UTF16_code_unit, then unsigned hash%bucketCount using __aeabi_uidivmod remainder.", "lsl #5+add; unsigned ldrh; __aeabi_uidivmod and r1 return"),
    "ResourceCache_DeleteNode": ("ResourceCache::DeleteNode", "cache", "Captures node+0x104 next, deletes node when non-null, and returns next; the this argument is unused.", "+0x104 load precedes operator_delete; next returned"),
    "CollectCacheResourcePointers": ("ResourceCache::CollectResourcePointers", "cache", "Walks all buckets/chains and appends each node+0x100 resource pointer to PointerVector.", "+0x100 address passed to PointerVector_PushBackDuplicate2; sole ClearCache caller"),
    "Resource_Initialize": ("Resource::Initialize", "resource", "Copies directory/name/full path, writes NUL at fileName[length-4], then tail-dispatches virtual Load(fullPath,filePak) through vtable offset +0x0c.", "field addresses +0xe8/+0xa8/+0x28; store at +0xa0+2*length; virtual slot 3"),
    "Resource_GetPath": ("Resource::GetPath", "resource", "Returns the full-path member at +0x28.", "add #0x28 and return; ReleaseResource caller"),
    "Resource_SetEngine": ("Resource::SetEngine", "resource", "Propagates engine to embedded IO, log, then Resource base.", "vtable slot 2 at 0x0013af48; ordered +0x08/+0x14/base calls"),
    "Resource_Ctor": ("Resource::Resource", "resource", "Constructs base/IO/log and zeroes path[64] at +0x28, name[32] at +0xa8, directory[32] at +0xe8 and the word at +0x128; base extent is 0x12c.", "exact FillMemory offsets/sizes and +0x128 store; vtable 0x0013af40"),
    "Resource_Dtor": ("Resource::~Resource (duplicate body)", "resource", "Duplicate ordinary destructor: destroys log, IO and base, returning this.", "derived-destructor call graph; member offsets agree with Resource_Ctor"),
    "Resource_VtableDtor": ("Resource::~Resource (vtable body)", "resource", "Vtable ordinary destructor: destroys log, IO and base, returning this; behavior matches the separately compiled Resource_Dtor body.", "vtable slot 0 at 0x0013af40; member destruction chain"),
    "TextureRes_LoadStx": ("TextureRes::Load", "resource-parser", "Forwards entryName/filePak to Texture_LoadStx on the embedded Texture at resource+0x12c.", "add #0x12c; vtable Load slot at 0x0013af34"),
    "ParseStxTexture": ("Texture::ParseStx", "resource-parser", "Reads three LE32 header words. Depth bits 4..5 select 1/2/3 or 4 bytes when zero; palette bits 6..7 independently select 64/2-byte entries, zero count becomes 256 and cursor aligns to four. Pixel allocation is size+4 with aligned payload and direct copy.", "mask/shift instructions, 0x100/0x40 constants, +4 alignment and field stores"),
    "LoadSojResource": ("ObjectRes::Load", "resource-parser", "Selection failure maps to 3; tell failure 8; allocation failure 4. Otherwise reads the whole entry, returns ParseSojModel status and frees the temporary buffer.", "FilePak call sequence and 3/8/4 branches; vtable Load slot at 0x0015cb44"),
    "ParseSojModel": ("ObjectRes::ParseSoj", "resource-parser", "Frees old arrays, allocates 0x34 materials and 0x30 surfaces, returns 6 on material error, ignores surface statuses, reads six bounds words, and frees both arrays after bounds when surface count is zero while retaining counts.", "0x34/0x30 allocation/destruction idioms and status-6 path; sole LoadSojResource caller"),
    "LoadSaiResource": ("Animation::Load", "resource-parser", "Propagates selection status directly; tell failure returns 8 and allocation failure 4. Otherwise reads the whole entry, returns ParseSaiAnimation status and frees the temporary buffer.", "FilePak call sequence and direct local_30 selection result; vtable Load slot at 0x0015fcd4"),
    "ParseSaiAnimation": ("Animation::ParseSai", "resource-parser", "Resets arrays, reads start/end/flags and 24-byte bounds records (duplicating one), signed16 track count plus padding, 0x44 internal keyframes with nine sign/magnitude rotations and three translations, and optional two-target morphs. Returns 0.", "0x44 stride, nine sign bits, 0x10000 diagonal and morphCount==2 branch; sole LoadSaiResource caller"),
    "LoadSauResource": ("AudioData::Load", "resource-parser", "Propagates selection status; sets sampleCount=compressedBytes*2, allocates compressed input and sampleCount*2 PCM bytes, zeroes/decodes/frees and returns 0 or 4. No Tell==-1 branch exists.", "shift-left counts and two operator_new_array calls; vtable Load slot at 0x0015f95c"),
    "DecodeSauAdpcm": ("AudioData::DecodeSauAdpcm (free helper)", "resource-parser", "Headerless mono ADPCM starts predictor/index at zero, consumes low nibble first, computes magnitude*step/4+step/8, clamps index 0..88 and predictor to signed16. Native unaligned final word load can cross the compressed allocation.", "shift sequence 0,4,...; table refs 0x0015fa68/0x0015fa88; clamp and strh instructions"),
    "GetAudioDataPcmSampleCount": ("AudioData::GetPcmSampleCount", "resource-parser", "Returns the 32-bit sample count at +0x12c.", "ldr +0x12c; same field written by LoadSauResource"),
    "GetAudioDataPcmBuffer": ("AudioData::GetPcmBuffer", "resource-parser", "Returns the PCM pointer at +0x130.", "ldr +0x130; same field written by LoadSauResource"),
    "Stream_GetSize": ("Stream::GetSize", "stream", "Returns stored size-1; an empty stream therefore returns -1.", "ldr +0x08 then sub #1"),
    "Stream_IsValid": ("Stream::IsValid", "stream", "Returns 1 when buffer!=null OR size==0, otherwise 0; empty/missing-file streams report valid.", "two tests joined at return-1 block; Stream constructors establish both fields"),
    "Stream_IsEnd": ("Stream::IsEnd", "stream", "Returns signed position>=size-1.", "size-1 compared with position using signed condition"),
    "Stream_Seek": ("Stream::Seek", "stream", "Origins 0/1/2 select offset, position+offset, size+offset. Invalid origins return 2; accepted destinations are signed 0<=destination<size, otherwise 5 without updating position.", "origin branches and signed ble/blt bounds checks"),
    "InputStream_Read": ("InputStream::Read", "stream", "Raw read requires signed position+bytes<size; success copies and advances, failure returns 5 without advancing.", "signed blt at 0x00117a34; CopyMemory and +0x0c update"),
    "OutputStream_Write": ("OutputStream::Write", "stream", "Reserves while position+bytes>=capacity, then copies/advances and sets size=position+1 whenever position>=old size; reserve errors propagate.", "signed capacity loop, CopyMemory, +0x0c/+0x08 updates and Reserve callee"),
    "Resource_GetDirectory": ("Resource::GetDirectory", "resource", "Returns the directory member at +0xe8; the existing native prototype uses int for both parameter and return.", "add #0xe8 and return; Resource_Ctor layout and save-state callers"),
    "Resource_GetName": ("Resource::GetName", "resource", "Returns the filename member at +0xa8; the existing native prototype uses int for both parameter and return.", "add #0xa8 and return; Resource_Ctor layout and save-state callers"),
    "TextureRes_SetEngine": ("TextureRes::SetEngine", "resource", "Calls the embedded Texture engine helper at +0x12c first, then Resource_SetEngine.", "add #0x12c and two ordered calls; vtable slot 2 at 0x0013af30"),
    "Texture_Resize": ("Texture::Resize", "resource-parser", "Calls Reset, sets dimensions/fixed dimensions and wrapped pixel size. newType only selects bytes per pixel through bits 4..5 (zero=4) and is not stored at +0x3c; allocates size+4, aligns pixels and stores GetPow2(width).", "Reset call, mask #0x30, no +0x3c store, allocation/alignment and GetPow2"),
    "Texture_LoadStxFile": ("Texture::LoadStxFile", "resource-parser", "Resets, resolves/opens rb, and maps open/tell/allocation failures to 3/8/4. CloseIoFile appears only on the successful read path before ParseStxTexture; early-return paths contain no close call.", "Open/Tell/Allocate branches and sole CloseIoFile call before parser"),
    "Texture_Reset": ("Texture::Reset", "resource-parser", "Frees and nulls pixel allocation +0x48 and palette +0x54. Clears width/height/depth and fixed dimensions only; retains aligned pixels +0x4c, pixel size +0x40, log2/type/palette count/transparency.", "two free/null branches and exact clear stores; absence of writes to retained fields"),
    "Stream_CtorDefault": ("Stream::Stream()", "stream", "Sets Stream vtable, buffer=null, stored size=0 and cursor=0.", "three zero stores; vtable address point 0x0015fef8"),
    "Stream_CtorSize": ("Stream::Stream(size)", "stream", "Sets vtable and stored size; only positive size allocates and clears four bytes. Cursor is never written, and nonpositive size also leaves buffer untouched.", "no +0x0c write anywhere; positive-only +0x04 allocation and FillMemory(...,4)"),
    "Stream_CtorCopy": ("Stream::Stream(other)", "stream", "Copies stored size and cursor; positive size deep-copies that many bytes. Nonpositive size leaves buffer untouched.", "+0x08/+0x0c copy, positive-only allocation and CopyMemory"),
    "Stream_CtorFromMemory": ("Stream::Stream(data,size)", "stream", "Sets vtable and sentinel-inclusive stored size; positive size deep-copies exactly size bytes. Cursor is never written, and nonpositive size leaves buffer untouched.", "no +0x0c write; positive-only +0x04 allocation and exact-size copy"),
    "Stream_DtorHelper": ("Stream::~Stream (helper)", "stream", "Restores Stream vtable, frees a non-null owned buffer and nulls it; size/cursor are retained.", "base/derived destructor callers and +0x04 free/null branch"),
    "Stream_GetData": ("Stream::GetData", "stream", "Returns the owned buffer pointer at +0x04.", "single +0x04 load and consumer caller"),
    "InputStream_CtorFromMemory": ("InputStream::InputStream(data,size)", "stream", "Delegates sentinel-inclusive deep-copy construction to Stream, then installs InputStream vtable; buffer/cursor retain the base behavior.", "base call and vtable 0x0013af18"),
    "InputStream_CtorDefault": ("InputStream::InputStream()", "stream", "Delegates empty construction to Stream, then installs InputStream vtable.", "base call and vtable 0x0013af18"),
    "InputStream_SetData": ("InputStream::SetData", "stream", "Frees old buffer, stores size=bytes+1 and cursor=0, allocates that stored size when positive and copies exactly bytes. The added sentinel contents are not initialized.", "+1 size store, zero cursor, allocation/copy length distinction"),
    "InputStream_ReadBool": ("InputStream::ReadBool", "stream", "Reads one byte under the sentinel bounds rule, normalizes zero/nonzero to 0/1, advances by one and returns 0; failure returns 5 without advancing.", "byte load, compare-with-zero result and +0x0c update"),
    "InputStream_ReadByte": ("InputStream::ReadByte", "stream", "Reads one raw byte under the sentinel bounds rule, advances by one and returns 0; failure returns 5 without advancing.", "unsigned byte load/store and +0x0c update"),
    "InputStream_ReadInt16BE": ("InputStream::ReadInt16BE", "stream", "Requires position+2<size, forms (b0<<8)|b1 from unsigned bytes, stores low16 and advances by two only on success.", "ldrb/lsl #8/orr/strh sequence and signed blt bounds"),
    "InputStream_ReadInt32BE": ("InputStream::ReadInt32BE", "stream", "Requires position+4<size, forms b0<<24|b1<<16|b2<<8|b3 and advances by four only on success.", "four unsigned ldrb/shift/orr operations and signed blt bounds"),
    "InputStream_ReadWideString": ("InputStream::ReadWideString", "stream", "Reads signed BE16 byte count; negative or count>character-capacity returns 5. Clears capacity*2 bytes, then directly copies count raw UTF-16 payload bytes without another payload bounds check or appended terminator; zero count succeeds.", "ldrsh signed checks, capacity lsl #1 clear and unchecked CopyMemory payload"),
    "InputStream_ReadFixedBE": ("InputStream::ReadFixedBE", "stream", "Reads one big-endian 16.16 word with the same four-byte assembly and sentinel rule as ReadInt32BE.", "four unsigned byte shifts and +0x0c update; vector/fixed callers"),
    "InputStream_ReadVec2BE": ("InputStream::ReadVec2BE", "stream", "Reads X then Y fixed-point words and stops at the first error.", "two ordered ReadFixedBE calls gated by zero status"),
    "InputStream_ReadVec3BE": ("InputStream::ReadVec3BE", "stream", "Reads X, Y then Z fixed-point words and stops at the first error.", "three ordered ReadFixedBE calls gated by zero status"),
    "InputStream_ReadVec4BE": ("InputStream::ReadVec4BE", "stream", "Reads X, Y, Z then W fixed-point words and stops at the first error.", "four ordered ReadFixedBE calls gated by zero status"),
    "InputStream_ReadBoundsBE": ("InputStream::ReadBoundsBE", "stream", "Reads minimum then maximum Vec3 records and stops at the first error.", "two ordered ReadVec3BE calls; GameUnit_LoadState caller"),
    "InputFileStream_Ctor": ("InputFileStream::InputFileStream", "stream", "Starts from raw base(data=null,size=0), opens rb and buffers the whole file with stored size=file length; cursor remains uninitialized. Tell failure retains size=-1 and closes; open failure retains size=0 but leaves buffer/cursor untouched.", "base constructor chain, store Tell result before -1 branch, and no cursor initialization"),
    "OutputStream_Reserve": ("OutputStream::Reserve", "stream", "New capacity=old+2*bytes, or +1 when unchanged. Allocates/replaces pBuffer and copies old-capacity bytes before checking allocation; failure returns 4 with old capacity retained and old allocation leaked, success updates capacity and frees old buffer.", "lsl #1 growth, AllocateMemory/CopyMemory precede null test, failure/success branches"),
    "OutputStream_Clear": ("OutputStream::Clear", "stream", "Sets stored size and cursor to zero while retaining buffer and capacity.", "only +0x08/+0x0c zero stores"),
    "OutputStream_Assign": ("OutputStream::Assign", "stream", "Clears then writes the other stored size including sentinel, returns this, and discards OutputStream_Write's status.", "other +0x04/+0x08 passed to Write; return this without testing r0"),
    "OutputStream_Append": ("OutputStream::Append", "stream", "Sets cursor=size-1 and writes the other stored size including sentinel; native return type is void and write status is discarded. Empty+empty retains size=0/cursor=-1/capacity=0; nonempty append to empty underflows the destination by one.", "size-1 store before Write and no status test"),
    "OutputStream_WriteBool": ("OutputStream::WriteBool", "stream", "Writes the incoming byte directly without boolean normalization, advances by one and maintains sentinel size; reserve errors propagate.", "strb of argument byte and Reserve(1) loop"),
    "OutputStream_WriteByte": ("OutputStream::WriteByte", "stream", "Writes one raw byte, advances by one and maintains sentinel size; reserve errors propagate.", "strb of argument byte and Reserve(1) loop"),
    "OutputStream_WriteInt16BE": ("OutputStream::WriteInt16BE", "stream", "Emits high byte then low byte, advances by two and maintains sentinel size; reserve errors propagate.", "ASR #8 plus two STRB operations and Reserve(2)"),
    "OutputStream_WriteInt32BE": ("OutputStream::WriteInt32BE", "stream", "Emits bytes 24/16/8/0 in order, advances by four and maintains sentinel size; reserve errors propagate.", "four ASR/STRB byte stores and Reserve(4)"),
    "OutputStream_WriteWideString": ("OutputStream::WriteWideString", "stream", "Null returns 2. Narrows UTF-16 byte count to signed16, writes it BE, then writes raw host-order code units without a terminator. After header success it discards payload Write's status and returns 0.", "strh/ldrsh narrowing, raw Write call and forced zero result at 0x001191d4"),
    "OutputStream_WriteFixedBE": ("OutputStream::WriteFixedBE", "stream", "Writes one 16.16 fixed-point word big-endian with sentinel maintenance; reserve errors propagate.", "four byte stores and Reserve(4); fixed/vector callers"),
    "OutputStream_WriteVec2BE": ("OutputStream::WriteVec2BE", "stream", "Writes X then Y fixed-point words and stops at the first error.", "two ordered WriteFixedBE calls gated by zero status"),
    "OutputStream_WriteVec3BE": ("OutputStream::WriteVec3BE", "stream", "Writes X, Y then Z fixed-point words and stops at the first error.", "three ordered WriteFixedBE calls gated by zero status"),
    "OutputStream_WriteVec4BE": ("OutputStream::WriteVec4BE", "stream", "Writes X, Y, Z then W fixed-point words and stops at the first error.", "four ordered WriteFixedBE calls gated by zero status"),
    "OutputStream_WriteBoundsBE": ("OutputStream::WriteBoundsBE", "stream", "Writes minimum then maximum Vec3 records and stops at the first error.", "two ordered WriteVec3BE calls; GameUnit_SaveState caller"),
    "OutputFileStream_Ctor": ("OutputFileStream::OutputFileStream", "stream", "Constructs output base and allocates a 0x0c-byte IO owner, opens wb and records open flag +0x18. On open failure it invokes the IO deleting destructor and sets pFile +0x14 to null; success retains the owner.", "open-failure virtual deleting-dtor call at 0x001198e4 followed by +0x14 zero store"),
    "OutputFileStream_Flush": ("OutputFileStream::Flush", "stream", "Checks only pFile +0x14: null returns 3; non-null writes stored size including sentinel, ignores WriteIoFile result and returns 0. Failed-open construction has already nulled pFile, so it takes the status-3 path.", "+0x14 null test, +0x08 byte count and ignored write result; constructor cleanup"),
    "InputDataStream_CtorFromMemory": ("InputDataStream::InputDataStream(data,size)", "stream", "Delegates raw sentinel-sized construction through InputStream, then installs InputDataStream vtable; no buffer/cursor initialization is added.", "constructor chain and vtable 0x0013af08"),
    "InputDataStream_CtorDefault": ("InputDataStream::InputDataStream()", "stream", "Delegates empty construction through InputStream, then installs InputDataStream vtable.", "constructor chain and vtable 0x0013af08"),
    "OutputStream_CtorDefault": ("OutputStream::OutputStream()", "stream", "Delegates empty Stream construction, installs OutputStream vtable and sets capacity +0x10 to zero.", "base call, vtable 0x0013aef8 and +0x10 zero store"),
    "OutputDataStream_CtorDefault": ("OutputDataStream::OutputDataStream()", "stream", "Delegates empty construction through OutputStream, then installs OutputDataStream vtable without adding fields.", "constructor chain and vtable 0x0013aee8"),
    "InputFileStream_CtorDuplicate": ("InputFileStream::InputFileStream (duplicate)", "stream", "Duplicate whole-file constructor with the same states as the primary: cursor uninitialized, tell failure retains size=-1, open failure retains size=0 with buffer/cursor untouched.", "independent duplicate instruction body and same base constructor chain"),
    "OutputFileStream_CtorDuplicate": ("OutputFileStream::OutputFileStream (duplicate)", "stream", "Duplicate output-file constructor: allocates IO and opens wb, but on failure deletes the IO owner and nulls +0x14 exactly like the primary.", "independent failure-path deleting-dtor call at 0x00119770 and +0x14 zero store"),
    "OutputFileStream_Dtor": ("OutputFileStream::~OutputFileStream", "stream", "When pFile is non-null and open flag is nonzero, closes and deletes the owner and nulls pFile; then destroys the output base. Does not call Flush.", "open-flag guard, CloseIoFile/deleting-dtor calls and no Flush callee; vtable slot 0"),
}

VTABLE = {
    "S3dFilePak_Ctor": "vtable address point 0x00146620",
    "S3dFilePak_Dtor": "vtable slot 0 @ 0x00146620=0x0009fa38",
    "S3dFilePak_DeletingDtor": "vtable slot 1 @ 0x00146624=0x0009fb08",
    "S3dFilePak_SetEngine": "vtable slot 2 @ 0x00146628=0x000a0370",
    "ResManager_Ctor": "vtable address point 0x0015d900",
    "ResManager_Dtor": "vtable slot 0 @ 0x0015d900=0x000f3bf4",
    "ResManager_DeletingDtor": "vtable slot 1 @ 0x0015d904=0x000f3a74",
    "Resource_Ctor": "vtable address point 0x0013af40",
    "Resource_VtableDtor": "vtable slot 0 @ 0x0013af40=0x0000f490",
    "Resource_SetEngine": "vtable slot 2 @ 0x0013af48=0x0000f3d4",
    "TextureRes_LoadStx": "TextureRes Load slot 3 @ 0x0013af34=0x0000f500",
    "LoadSojResource": "ObjectRes Load slot 3 @ 0x0015cb44=0x000e8198",
    "LoadSauResource": "AudioData Load slot 3 @ 0x0015f95c=0x00114b30",
    "LoadSaiResource": "Animation Load slot 3 @ 0x0015fcd4=0x00115184",
    "TextureRes_SetEngine": "TextureRes SetEngine slot 2 @ 0x0013af30=0x0000f538",
    "Stream_CtorDefault": "Stream vtable address point 0x0015fef8",
    "InputStream_CtorFromMemory": "InputStream vtable address point 0x0013af18",
    "InputStream_CtorDefault": "InputStream vtable address point 0x0013af18",
    "InputDataStream_CtorFromMemory": "InputDataStream vtable address point 0x0013af08",
    "InputDataStream_CtorDefault": "InputDataStream vtable address point 0x0013af08",
    "InputFileStream_Ctor": "InputFileStream vtable address point 0x00160028",
    "InputFileStream_CtorDuplicate": "InputFileStream vtable address point 0x00160028",
    "OutputStream_CtorDefault": "OutputStream vtable address point 0x0013aef8",
    "OutputDataStream_CtorDefault": "OutputDataStream vtable address point 0x0013aee8",
    "OutputFileStream_Ctor": "OutputFileStream vtable address point 0x0015fee8",
    "OutputFileStream_CtorDuplicate": "OutputFileStream vtable address point 0x0015fee8",
    "OutputFileStream_Dtor": "OutputFileStream slot 0 @ 0x0015fee8=0x00119adc",
}

EXTRA_REFS = {
    "S3dFilePak_Ctor": [".agent_work/arm/vtables_all.txt"],
    "S3dFilePak_Dtor": [".agent_work/arm/vtables_all.txt"],
    "S3dFilePak_DeletingDtor": [".agent_work/arm/vtables_all.txt"],
    "S3dFilePak_SetEngine": [".agent_work/arm/vtables_all.txt"],
    "ResManager_GetResource": [".agent_work/arm/resource_strings.txt", ".agent_work/arm/resource_string_xrefs.txt"],
    "ResManager_Ctor": [".agent_work/arm/vtables_all.txt"],
    "ResManager_Dtor": [".agent_work/arm/vtables_all.txt"],
    "ResManager_DeletingDtor": [".agent_work/arm/vtables_all.txt"],
    "Resource_Ctor": [".agent_work/arm/vtables_all.txt", ".agent_work/arm/struct_layouts.txt"],
    "Resource_VtableDtor": [".agent_work/arm/vtables_all.txt"],
    "Resource_SetEngine": [".agent_work/arm/vtables_all.txt"],
    "ResourceCache_Find": [".agent_work/arm/00098bd4.asm", ".agent_work/arm/struct_layouts.txt"],
    "ResourceCache_Insert": [".agent_work/arm/00098bd4.asm", ".agent_work/arm/struct_layouts.txt"],
    "TextureRes_LoadStx": [".agent_work/arm/vtables_all.txt"],
    "LoadSojResource": [".agent_work/arm/vtables_all.txt"],
    "LoadSauResource": [".agent_work/arm/vtables_all.txt", ".agent_work/arm/struct_layouts.txt"],
    "LoadSaiResource": [".agent_work/arm/vtables_all.txt"],
    "DecodeSauAdpcm": [".agent_work/arm/00114ce0.asm"],
    "TextureRes_SetEngine": [".agent_work/arm/vtables_all.txt"],
    "Stream_CtorDefault": [".agent_work/arm/vtables_all.txt", ".agent_work/arm/struct_layouts.txt"],
    "Stream_CtorSize": [".agent_work/arm/struct_layouts.txt"],
    "InputStream_CtorFromMemory": [".agent_work/arm/vtables_all.txt"],
    "InputStream_CtorDefault": [".agent_work/arm/vtables_all.txt"],
    "InputDataStream_CtorFromMemory": [".agent_work/arm/vtables_all.txt"],
    "InputDataStream_CtorDefault": [".agent_work/arm/vtables_all.txt"],
    "InputFileStream_Ctor": [".agent_work/arm/vtables_all.txt", ".agent_work/arm/00117b34.asm", ".agent_work/arm/001174b8.asm", ".agent_work/arm/0011773c.asm"],
    "InputFileStream_CtorDuplicate": [".agent_work/arm/vtables_all.txt", ".agent_work/arm/00117b34.asm", ".agent_work/arm/001174b8.asm"],
    "OutputStream_CtorDefault": [".agent_work/arm/vtables_all.txt", ".agent_work/arm/struct_layouts.txt"],
    "OutputDataStream_CtorDefault": [".agent_work/arm/vtables_all.txt"],
    "OutputFileStream_Ctor": [".agent_work/arm/vtables_all.txt", ".agent_work/arm/struct_layouts.txt", ".agent_work/arm/00119cc4.asm"],
    "OutputFileStream_CtorDuplicate": [".agent_work/arm/vtables_all.txt", ".agent_work/arm/00119cc4.asm"],
    "OutputFileStream_Dtor": [".agent_work/arm/vtables_all.txt"],
    "OutputFileStream_Flush": [".agent_work/arm/001197c8.asm", ".agent_work/arm/00119654.asm", ".agent_work/arm/struct_layouts.txt"],
}

DISCREPANCIES = {
    "ResManager_GetResource": "DOC-WRONG candidate: the unconditional statement 'Invalid types return null' is incomplete. The first type switch branches directly to directory/key construction for type>3 with the extension buffer uninitialized and searches all caches before the later default-null miss path (0x000e4ed0..0x000e4edc, 0x000e4ff4..0x000e5054).",
    "ResourceCache_Find": "DOC-WRONG candidate for resmanager_api.md and Ghidra ResourceCacheNode: key comparison starts at node+0x00, not key+0x04. This independently agrees with ResourceCache_Insert and CopyWideString.",
    "ResourceCache_Insert": "DOC-WRONG candidate: the bucket/hash word stored at node+0x00 is overwritten by CopyWideString(node,key); no persistent hash at +0x00 survives insertion. Key starts at +0x00; +0x80..+0xff remains uncharacterized.",
    "Resource_Ctor": "DOC-WRONG candidate for current Ghidra Resource/AudioData data types, not the active document: instructions prove Resource prefix fields at +0x28/+0xa8/+0xe8/+0x128 and total base extent 0x12c, while the existing Ghidra Resource type is 0x14 bytes too short at the prefix.",
    "LoadSauResource": "DOC-WRONG candidate for current Ghidra AudioData data type: native sampleCount/pcm fields are +0x12c/+0x130 and manager allocation is 0x134; the existing Ghidra Resource base embedded in AudioData is 0x14 bytes too short.",
    "Stream_CtorSize": "DOC-WRONG candidate for the cached Ghidra comment 'cursor remains zero': no instruction writes nPosition +0x0c. The sized constructor leaves cursor uninitialized, and size<=0 leaves pBuffer uninitialized as well.",
    "InputFileStream_Ctor": "DOC-WRONG candidate for symbian3rd_streams.md: Tell is stored to nSize before the -1 test at 0x001185b0..0x001185cc, so tell failure yields GetSize=-2, not empty-stream -1. The base chain 0x00117b34/0x001178ec/0x001174b8 does not initialize buffer or cursor at size zero; open failure has size=0 but is not a fully initialized empty stream.",
    "InputFileStream_CtorDuplicate": "DOC-WRONG candidate: the independent duplicate also stores Tell=-1 into nSize and uses the same base chain that leaves buffer/cursor untouched, corroborating the primary constructor correction.",
    "OutputFileStream_Ctor": "DOC-WRONG candidate for symbian3rd_streams.md: open failure deletes pFile and stores null at +0x14 (0x001198a4..0x001198f0). Therefore failed-open Flush returns 3; the document's claim that it still attempts a write is contradicted by both constructor bodies and Flush's null test.",
    "OutputFileStream_CtorDuplicate": "DOC-WRONG candidate: the duplicate independently deletes and nulls pFile on open failure at 0x00119730..0x0011977c, confirming failed-open Flush takes its null-pointer status-3 path.",
    "OutputFileStream_Flush": "DOC-WRONG candidate for the failed-open example in symbian3rd_streams.md: Flush itself does check only pFile and ignores write results, but both constructors null pFile on open failure, so failed-open Flush returns 3 instead of attempting WriteIoFile.",
}


def parse_body(address):
    text = (ROOT / f"{address}.c").read_text(encoding="utf-8")
    signature = re.search(r"^// Exact native signature: (.*)$", text, re.MULTILINE).group(1)
    body_end = re.search(r"^// Body: 0x[0-9a-f]+\.\.0x([0-9a-f]+)$", text, re.MULTILINE).group(1)
    callers = json.loads(re.search(r"^// callers: (.*)$", text, re.MULTILINE).group(1))
    callees = json.loads(re.search(r"^// callees: (.*)$", text, re.MULTILINE).group(1))
    return signature, body_end, callers, callees


def records_for(bodies, start_id):
    records = []
    for number, (address, name) in enumerate(bodies, start_id):
        class_method, subsystem, behavior, anchor = INFO[name]
        signature, body_end, callers, callees = parse_body(address)
        corroboration = VTABLE.get(name)
        if corroboration is None:
            if callers or callees:
                corroboration = f"resolved native call neighborhood ({len(callers)} callers/{len(callees)} callees)"
            else:
                corroboration = "cross-body native field-width/constant consistency"
        notes = f"native_signature={signature}; body_end=0x{body_end}; {behavior} Anchor: {anchor}."
        if name in DISCREPANCIES:
            notes += " " + DISCREPANCIES[name]
        refs = [f".agent_work/arm/{address}.c", f".agent_work/arm/{address}.asm"] + EXTRA_REFS.get(name, [])
        refs = list(dict.fromkeys(refs))
        records.append({
            "id": f"A1-R-{number:03d}",
            "arm_addr": f"0x{address}",
            "mips_addr": None,
            "class_method": class_method,
            "proposed_name": name,
            "subsystem": subsystem,
            "match": {"confidence": "CONFIRMED", "anchors": [anchor, corroboration]},
            "class": "UNRESOLVED",
            "direction": "n/a",
            "evidence_refs": refs,
            "portable_impact": "none",
            "actions_applied": [],
            "status": "arm-curated",
            "owner": "A1",
            "notes": notes,
            "_signature": signature,
            "_behavior": behavior,
            "_confidence": "CONFIRMED",
            "_discrepancy": DISCREPANCIES.get(name),
        })
    return records


def write_outputs(records):
    OUT.mkdir(parents=True, exist_ok=True)
    public = [{k: v for k, v in record.items() if not k.startswith("_")} for record in records]
    (OUT / "arm_resource_claims.jsonl").write_text("".join(json.dumps(record, ensure_ascii=False, separators=(",", ":")) + "\n" for record in public), encoding="utf-8")
    lines = ["address\tname\tsignature\tkind/anchors\tcache_path"]
    for record in records:
        address = record["arm_addr"][2:]
        anchors = "; ".join(record["match"]["anchors"]).replace("\t", " ")
        caches = f".agent_work/arm/{address}.c;.agent_work/arm/{address}.asm"
        lines.append(f"0x{address}\t{record['proposed_name']}\t{record['_signature']}\t{anchors}\t{caches}")
    (OUT / "arm_native_index.tsv").write_text("\n".join(lines) + "\n", encoding="utf-8")

    counts = Counter(record["_confidence"] for record in records)
    md = [
        "# A1 ARM resource/FilePak/cache/stream claim package",
        "",
        f"Scope: {len(records)} curated ARM bodies from `/7days.bin` (display `out.bin`), ARM:LE:32:v5t LE. Addresses are corrected native offsets; no MIPS pairing or taxonomy decision has been made. Confidence counts: " + ", ".join(f"{key}={value}" for key, value in sorted(counts.items())) + ".",
        "",
        "Every row has cached decompilation and instruction evidence. Exact native signatures are repeated in `arm_native_index.tsv` and JSONL notes. `class=UNRESOLVED`, `mips_addr=null`, and `direction=n/a` are intentional until cross-binary pairing. Native edits: zero.",
        "",
        "## Navigable body claims",
        "",
    ]
    section_titles = {
        "filepak": "FilePak and archive helpers",
        "resmanager": "Resource manager",
        "cache": "Resource cache",
        "resource": "Resource base",
        "resource-parser": "Resource loaders and parsers",
        "stream": "Streams",
    }
    current = None
    for record in records:
        if record["subsystem"] != current:
            current = record["subsystem"]
            md.extend([f"### {section_titles[current]}", ""])
        md.append(f"- <a id=\"{record['id'].lower()}\"></a>**{record['id']} · {record['arm_addr']} · {record['_confidence']} — {record['class_method']}**  ")
        md.append(f"  Existing `{record['proposed_name']}`; native `{record['_signature']}`.  ")
        md.append(f"  {record['_behavior']}  ")
        md.append(f"  Anchors: {'; '.join(record['match']['anchors'])}. Evidence: `{record['evidence_refs'][0]}`, `{record['evidence_refs'][1]}`.")
        if record["_discrepancy"]:
            md.append(f"  **{record['_discrepancy']}**")
        md.append("")

    md.extend([
        "## Struct, enum and global claims",
        "",
        "- `s3dFilePak` is 0x48 bytes. Instruction-backed offsets are base +0x00, IO +0x08, archiveSize +0x14, allocationBase +0x18, signed16 count/index +0x1c/+0x1e, table +0x20, selected start/end/current +0x24/+0x28/+0x2c, mode +0x30 and log +0x34. `PakEntry` is 0x44 bytes: name[64] then LE32 absolute offset. CONFIRMED by Open/Select/Close and `struct_layouts.txt`.",
        "- `ResManager` is 0x70 bytes: base +0x00, four 8-byte caches at +0x08, embedded FilePak +0x28. Each bucket/node allocation stride is 0x108. CONFIRMED by manager/cache constructors and manager allocation sites.",
        "- `Resource` base extent is 0x12c: base/IO/log prefix +0x00..+0x27, path[64] +0x28, name[32] +0xa8, directory[32] +0xe8, unknown word +0x128. `AudioData` adds sampleCount +0x12c and PCM pointer +0x130, total 0x134. CONFIRMED by constructors/accessors/manager sizes; current Ghidra Resource/AudioData types are stale DOC-WRONG candidates.",
        "- `ResourceCacheNode` correction: key starts at +0x00, resource is +0x100 and next +0x104. The +0x00 bucket store is overwritten by the key copy, and +0x80..+0xff is UNVERIFIED tail storage. A 128-code-unit key capacity is PROBABLE from the 0x100 bytes preceding resource and the manager's 128-unit local key, but native copy is unbounded. The documented hash+0/key+4 layout is a DOC-WRONG candidate. Evidence: `000e5584.asm`, `000e570c.asm`, `00098bd4.asm`.",
        "- `Texture` is 0x58 bytes with width/height +0x28/+0x2c, fixed dimensions +0x30/+0x34, log2 +0x38, type +0x3c, pixel size +0x40, depth/transparency +0x44/+0x45/+0x46, allocation/aligned pixels +0x48/+0x4c and palette count/pointer +0x50/+0x54. CONFIRMED for parser-touched fields; untouched-field initialization is covered only where a body row says so.",
        "- Stream layouts are `Stream`/Input/InputData/InputFile 0x10 bytes (vptr +0x00, buffer +0x04, size +0x08, cursor +0x0c), Output/OutputData 0x14 (capacity +0x10), and OutputFile 0x1c (IO pointer +0x14, open flag +0x18). Their vtables contain ordinary/deleting destructors only; read/write/seek helpers are nonvirtual. CONFIRMED by constructors, field instructions and `vtables_all.txt`.",
        "- Numeric statuses observed in this batch: 0 success, 2 invalid seek origin/null wide string, 3 SOJ/STX selection/open or null output-file IO failure, 4 allocation failure, 5 access/selection/bounds failure, 6 SOJ material format failure, 8 tell/size failure. Symbolic S2D-style names are supporting lineage, not native enum symbols; no Ghidra enum was present in the bounded enum queries.",
        "- Vtable anchors are cached in `vtables_all.txt` and `vtable_xrefs.txt`: FilePak start 0x00146618/address point 0x00146620; Resource 0x0013af38/0x0013af40 with pure loader 0x000000bd; ResManager 0x0015d8f8/0x0015d900; TextureRes 0x0013af20/0x0013af28; ObjectRes 0x0015cb30/0x0015cb38; AudioData 0x0015f948/0x0015f950; Animation 0x0015fcc0/0x0015fcc8. Stream address points are Stream 0x0015fef8, Input 0x0013af18, InputData 0x0013af08, InputFile 0x00160028, Output 0x0013aef8, OutputData 0x0013aee8 and OutputFile 0x0015fee8.",
        "- Resource extension strings are `%s.sau` 0x0015c7e8, `%s.soj` 0x0015c7f8, `%s.sai` 0x0015c808, `%s.stx` 0x0015c818, default directory `.\\common\\` 0x0015c828. String results and xrefs are cached in `resource_strings.txt` and `resource_string_xrefs.txt`.",
        "- ADPCM table pointers resolve through literal cells 0x00114ec8/0x00114ecc to step table 0x0015fa68 and index adjustments 0x0015fa88. The decoder's shift/clamp instructions are in `00114ce0.asm`.",
        "",
        "## DOC-WRONG candidates requiring A0 adjudication",
        "",
        "1. **ResourceCacheNode key/hash layout (CONFIRMED native correction).** `ResourceCache_Find` passes the node base to `wcscmp` at 0x000e55ec..0x000e55f4. `ResourceCache_Insert` stores the bucket at [node,#0] at 0x000e583c..0x000e5844, then passes the same node base to `CopyWideString` at 0x000e5848..0x000e5850. `CopyWideString` writes the first UTF-16 unit at [destination,#0] at 0x00098bf4..0x00098c00. These two independent native paths contradict hash+0/key+4 and prove the bucket store is overwritten.",
        "2. **Ghidra Resource/AudioData layouts (CONFIRMED native correction; active docs already agree).** Resource_Ctor uses +0x28/+0xa8/+0xe8/+0x128 at 0x0000f100..0x0000f144. LoadSauResource and accessors use +0x12c/+0x130, while ResManager allocates 0x134 at 0x000e50fc. The current Ghidra Resource type starts path at +0x14 and yields undersized AudioData fields at +0x118/+0x11c.",
        "3. **Invalid resource-type statement (CONFIRMED control-flow omission; outcome remains input/stack dependent).** `ResManager_GetResource` branches type>3 directly to 0x000e4f3c without initializing the extension buffer, constructs a key at 0x000e4ff4..0x000e500c, and calls cache Find at 0x000e5054. The default-null return belongs to the later construction switch. Replace the unconditional 'invalid types return null' wording with this miss-path qualification.",
        "4. **Sized-stream cursor comment (CONFIRMED Ghidra-comment correction).** `Stream_CtorSize` writes vtable +0x00 and size +0x08, with positive-only buffer allocation +0x04, then returns at 0x001172fc. There is no cursor +0x0c store. The cached 'cursor remains zero' comment must instead say cursor is untouched; nonpositive size also leaves buffer untouched.",
        "5. **Input-file failure states (CONFIRMED active-document correction).** Both constructors store Tell's result into size before testing -1 (primary 0x001185b0..0x001185cc; duplicate 0x00118440..0x0011845c), so tell failure makes GetSize=-2. Their base chain 0x00117b34 -> 0x001178ec -> 0x001174b8 writes no buffer/cursor at size zero. Open failure retains size=0/GetSize=-1 and IsValid=1, but buffer and cursor are indeterminate; tell failure retains size=-1 rather than an initialized empty state.",
        "6. **Failed-open output-file flush (CONFIRMED active-document correction).** Primary and duplicate constructors both delete and null pFile after wb open failure (primary 0x001198a4..0x001198f0; duplicate 0x00119730..0x0011977c). Flush returns 3 on null pFile at 0x00119cd8..0x00119cec. Thus failed-open Flush does not attempt WriteIoFile; its non-null path still writes the sentinel-inclusive stored size and ignores the write result.",
        "",
        "## Scope limits and next steps",
        "",
        "This is an ARM resource-scope batch, not whole-core coverage. No MIPS body was decompiled or classified, no portable behavior was treated as native authority, and no Ghidra errata were applied. Pairing should use the cached anchors first. The invalid-type uninitialized-key path, cache-node tail, and malformed/negative-size stream states remain open for targeted follow-up; see `requests.md`.",
        "",
    ])
    (OUT / "arm_resource_claims.md").write_text("\n".join(md), encoding="utf-8")


def main():
    phase = sys.argv[1] if len(sys.argv) > 1 else "1"
    if phase == "1":
        records = records_for(PHASE1, 1)
    elif phase == "all":
        records = records_for(PHASE1 + PHASE2, 1)
    else:
        raise SystemExit("usage: build_package.py [1|all]")
    write_outputs(records)
    print(f"wrote {len(records)} claims to {OUT}")


if __name__ == "__main__":
    main()
