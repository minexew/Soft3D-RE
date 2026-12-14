# Symbian `ResManager` and resource-cache API

**Covers:** Symbian `ResManager` and resource-cache API.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Scope

This document covers `SymbianBin/out.bin` (`out.bin` in Ghidra). Native addressing follows `../conventions.md`. RTTI names the class `ResManager`; the portable reconstruction calls it
`s3dResManager` to match the neighboring Soft3D classes. The recovered types, function names, and
signatures are applied in Ghidra.

## Class layout

`ResManager` inherits `s3dBase` and is allocated as **0x70 bytes** by `S3dEngine_ctor`.

| Offset | Size | Meaning |
|---:|---:|---|
| `+0x00` | 8 | `s3dBase`: vptr and engine/context pointer. |
| `+0x08` | 32 | Four `ResourceCache` objects, each 8 bytes. |
| `+0x28` | 72 | Embedded `s3dFilePak`. |

Each cache contains a 32-bit bucket count and a pointer to `bucketCount` 0x108-byte bucket records.
The manager constructs four caches with **256 buckets** each. Only the bucket record's `next` field
at `+0x104` is needed for a bucket head.

A cache node also occupies 0x108 bytes. Native Find/Remove/Insert instructions establish these fields:

| Offset | Meaning |
|---:|---|
| `+0x000` | Key base: UTF-16 on Symbian ARM and narrow bytes on A320. Exact capacity is unverified. |
| `+0x100` | `Resource *resource`. |
| `+0x104` | `ResourceCacheNode *next`. |

Insertion transiently stores the bucket number at node `+0x00`, then overwrites it by copying the key to
the same address. No persistent hash survives in the node. The purpose of bytes `+0x80..+0xff` and the
exact key capacity remain unverified. The four caches are retention/cache levels, **not** resource-type
arrays. Type and cache level are independent arguments.

## Manager entry points

| Address | Function | Behavior |
|---:|---|---|
| `0x000f3450` | `ResManager_Ctor` | Constructs the base, four 256-bucket caches, and the embedded FilePak. |
| `0x000f3bf4` | `ResManager_Dtor` | Clears all four caches, explicitly closes and destroys the FilePak, then destroys the caches and base. |
| `0x000f3a74` | `ResManager_DeletingDtor` | Deleting destructor. |
| `0x000e4e78` | `ResManager_GetResource` | Gets a cached resource or constructs, loads, and caches it. |
| `0x000e549c` | `ResManager_ReleaseResource` | Removes a resource from the first cache containing its path and deletes it; null is ignored. |
| `0x000e5390` | `ResManager_ClearCache` | Deletes every resource in one cache level and releases all its nodes. |
| `0x000317c8` | `GetFilePakFromManager` | Returns `manager + 0x28`. |
| `0x00071b5c` | `OpenGameResourceArchive` | Opens the embedded FilePak in streaming mode and discards the open status. |

The manager inherits `s3dBase::SetEngine`; it does not override that slot. `GetResource` passes the
manager's engine pointer to each newly constructed resource.

## Name and directory construction

`ResManager_GetResource(manager, type, cacheLevel, name, directory)` returns null for a null or
empty `name`. The type selects both extension and concrete class:

| Type | Extension | Concrete RTTI class | Allocation size |
|---:|---|---|---:|
| 0 | `.sau` | `AudioData` | `0x134` |
| 1 | `.soj` | `ObjectRes` | `0x15c` |
| 2 | `.sai` | `Animation` | `0x178` |
| 3 | `.stx` | `TextureRes` | `0x184` |

Directory handling is:

```text
null                    -> .\common\
starts with '.'         -> unchanged
starts with '\'         -> prefix '.'
anything else           -> prefix '.\'
non-null, no trailing '\' -> append '\'
```

The cache key is `normalizedDirectory + name + extension`. Comparisons use case-sensitive UTF-16
`wcscmp`.

## Cache lookup and promotion

All four levels are searched in ascending order. On a hit, the existing pointer is returned without
checking its concrete type. If the requested level is lower than the level where it was found, the
node is removed and the resource is inserted at the requested level. A higher requested level leaves
the resource where it was.

The hash is unsigned 32-bit arithmetic followed by an unsigned bucket remainder:

```c
uint32_t hash = 0;
for each UTF-16 code unit c before NUL:
    hash = hash * 33 + c;
bucket = hash % bucketCount;
```

A320 uses the same multiply-by-33 and unsigned remainder but adds signed narrow bytes rather than
unsigned UTF-16 code units, so high-byte inputs can select different buckets. The computed hash selects
the bucket but is not retained in the inserted node.

Nodes are appended to the bucket chain. Native insertion has a duplicate-checking defect: it first
compares against the bucket record's uninitialized key area and never compares the last actual node,
so inserting an already-present key can succeed and link a duplicate. Native execution confirms two
successful insertions of the same key. Both architectures then store the bucket at node `+0x00` and
overwrite it with the key copied to that same address. The portable helper rejects duplicates
deterministically as an ownership-safety difference, avoiding ambiguous nodes and double resource
deletion during cache clearing. `GetResource` searches before inserting, so this helper edge is not
reachable through its normal miss path; it still returns the resource pointer without checking
insertion success.

On a miss, the manager constructs the requested class, sets its engine, initializes its paths, and
invokes the virtual loader through the embedded FilePak. Loader success returns zero; the resource
is then cached. A loader error deletes the resource and returns null. For an invalid type, both
binaries skip extension initialization, construct a key using indeterminate stack contents, and search
all caches before reaching the default-null construction miss path. The concrete invalid-type result
is therefore stack-state dependent rather than an unconditional immediate null.

## Cache implementation helpers

| Address | Function |
|---:|---|
| `0x000f385c` | `ResourceCache_Ctor` |
| `0x000f3908` | `ResourceCache_Dtor` |
| `0x000e5584` | `ResourceCache_Find` |
| `0x000e570c` | `ResourceCache_Insert` |
| `0x000e5640` | `ResourceCache_Remove` |
| `0x000e5b18` | `ResourceCache_ClearNodes` |
| `0x000e5bd0` | `ResourceCache_Hash` |
| `0x000e5c5c` | `ResourceCache_DeleteNode` |

`ResManager_ClearCache` first gathers resource pointers using the small dynamic-pointer-array
helpers at `0x000e5868` through `0x000e5d54`, deletes each through its deleting destructor, and only
then frees the cache nodes.

## Portable reconstruction

The implementation is in `Reversed_Game/src/soft3d/s3dResManager.*`, with `Resource`, `AudioData`,
`ObjectRes`, `Animation`, `TextureRes`, and `Texture` in neighboring files. The C++ version uses
portable ownership containers while preserving lookup order, path construction, promotion,
loader status handling, and known parser quirks.

Native `ResManager_ClearCache` and `ReleaseResource` delete the selected resources even when pooled
units still hold their pointers. The portable manager deliberately retires evicted/released objects
into `retiredResources` until manager destruction instead of freeing them immediately. This is an
intentional host-memory-safety difference, not a claim about native ownership. It prevents pooled
enemies from dereferencing freed level-3 animations during subsequent map loads; lookup, cache
removal, promotion, and native call ordering are otherwise unchanged.

`Reversed_Game/tests/test_s3dresmanager.cpp` exercises synthetic instances of all four formats,
hash-bucket operation, cache hits and promotion, directory normalization, release and clearing, and
real resources from `src/resources/res.spk`. Resource formats and exact parser behavior are
documented in `resource_parsing_api.md`.

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P05.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p05-c03"></a>**P05-C03** | Zeroes path[64], name[32], directory[32], unknown; initialization copies directory/name/path then strips four extension characters and invokes virtual Load(path,filePak). Engine order IO, log, base. |
| <a id="p05-c04"></a>**P05-C04** | Types 0–3 map sau/soj/sai/stx and allocation sizes; null/empty names fail. Directory normalization, ascending cache search, type-agnostic hit, lower-level promotion, load/delete-on-error match. Invalid types use an indeterminate extension for key construction/cache search before the later default-null miss; their concrete result is unverified. |
| <a id="p05-c05"></a>**P05-C05** | Four caches of 256 native 0x108-byte bucket records; hash=(hash*33+UTF16)%count. Find/remove compare from node `+0x00`; resource/next are `+0x100/+0x104`. Insert transiently stores the bucket at `+0x00`, then overwrites it with the key; no persistent hash survives. Native Insert compares bucket-record garbage and skips the last actual node's key, accepting duplicate keys. |
| <a id="p05-c06"></a>**P05-C06** | Destructor clears levels 0–3, closes FilePak, destroys caches/base. Clear gathers resource pointers, deletes resources then nodes; release removes first matching path then deletes even if no node was found. |
