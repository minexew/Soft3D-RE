# GameEngine and software rendering API

**Covers:** GameEngine and software rendering API.
**Read when:** working on this format, subsystem, analysis, or its native evidence.
**Read instead:** `../README.md` for navigation; `../conventions.md` for shared evidence and status rules.


## Engine and game-specific object

RTTI distinguishes `Engine` from its game-specific `GameEngine` subclass. `S3dEngine_ctor`
(`0x000f1584`) constructs the reusable engine prefix; `GameEngine_ctor` (`0x0006e4dc`) extends it to
a 0x1125c-byte object containing the scene, UI, script, font, menu, and game-state data.

### Verified `Engine` fields

| Offset | Type | Meaning |
|---:|---|---|
| `+0x00` | `s3dBase` | Base and engine link. |
| `+0x08` | `int32_t` | Running flag. |
| `+0x0c`, `+0x10` | `uint32_t` | Frame-limiter timestamps. |
| `+0x14` | `uint32_t` | Target FPS, set to 17 by `GameEngine_Init`. |
| `+0x18` | `int32_t` | Legacy real-FPS display field; not initialized or updated in this build. |
| `+0x1c` | `uint32_t` | Frame interval in microseconds. |
| `+0x20` | `int16_t` | Pre-update hook enable. |
| `+0x22` | `int16_t` | Post-update hook enable. |
| `+0x24` | `int16_t` | Renderable-submission hook enable. |
| `+0x26` | `int16_t` | Render-preparation hook enable. |
| `+0x28` | `int32_t` | Presentation enable. |
| `+0x2c` | `s3dTimer` | Current-time provider, constructed at `0x000e47e8`. |
| `+0x38` | `s3dIO` | Embedded IO. |
| `+0x44` | `s3dLog` | Embedded logger. |
| `+0x58` | `s3dMemInfo` | Empty memory-info class shell; see `symbian3rd_debug.md`. |
| `+0x60` | `s3dExit` | Empty exit-state class shell with no exit operation. |
| `+0x68`, `+0x6c` | `int32_t` | Width and height. |
| `+0x74` | `s3dVideo` | Embedded platform-video forwarder. |
| `+0x80` | `RenderQueues *` | 0xb0c-byte, seven-queue allocation. |
| `+0x84` | `s3dResManager *` | Resource cache and FilePak owner. |
| `+0x88` | `AudioManager *` | Software audio subsystem. |
| `+0x8c` | `Input *` | Input state. |
| `+0x90` | `Camera *` | 0x168-byte camera/projection helper; constructor `Camera_Ctor` `0x000fc8c0`. |
| `+0x94` | `Renderer *` | 0x1a388-byte renderer. |
| `+0x98` | `ScreenBlitter *` | 0x134-byte 2D blitter. |
| `+0x9c`, `+0xa0` | observer pointers (`void *` in Ghidra) | 8-byte phone-services subobject (`CPhoneServices_Ctor` `0x000ae6bc`): `CSmsSessionObserver` (`+0x9c`, `pSmsSessionObserver`) and `CPhoneObserver` (`+0xa0`, `pPhoneObserver`); notified on start/resume/suspend. |

The `Engine` vtable at `0x0015d7b0` and `GameEngine` vtable at `0x00141888` establish the hook order
below. Previously undefined vtable-target functions have been created and named in Ghidra.

| Slot | Base purpose | `GameEngine` override |
|---:|---|---|
| `+0x0c` | Init | `GameEngine_Init` `0x0006ebc0` |
| `+0x10` | Shutdown | `GameEngine_Shutdown` `0x000705b4` |
| `+0x14` | Load state | `GameEngine_LoadConfigSdt` `0x0006f39c` |
| `+0x18` | Save state | `GameEngine_SaveConfigSdt` `0x0006f6a4` |
| `+0x1c` | Suspend | `Engine_Suspend` |
| `+0x20` | Resume | `Engine_Resume` |
| `+0x24` | PreUpdate | `0x0007080c` → `Scene_Update` |
| `+0x28` | PostUpdate | `0x000708d8` → `Scene_PostUpdate` |
| `+0x2c` | Update | `0x00070918`, empty in this game build |
| `+0x30` | PrepareRender | `0x00070958` → `Scene_PrepareRender` |
| `+0x34` | SubmitRenderables | `0x000709e4` → `Scene_SubmitRenderables`, UI submission |
| `+0x38` | PostRender | `0x00070a70`, empty in this game build |
| `+0x3c` | DrawFPS | `0x00070ab0`, empty in this game build |

The reusable `Engine` declares the initialization, state, update, submission, and rendering hooks as
pure virtual. `Suspend` and `Resume` are concrete virtual methods. `UpdateFrame` and `RenderFrame`
are nonvirtual helpers called directly by `RunFrame`, not vtable slots. The four 16-bit hook enables
have direct setters: `Engine_SetPreUpdateEnabled` (`0x000f2ffc`), `Engine_SetPostUpdateEnabled`
(`0x000f302c`), `Engine_SetSubmitEnabled` (`0x000f305c`), and `Engine_SetPrepareEnabled`
(`0x000f308c`). Ink uses them to suppress and later restore game processing; see
`symbian3rd_shaders.md`. The final `DrawFPS` implementation at `Engine_DrawFPS` (`0x000f2c30`)
formats the real-FPS field with `"%d"` and draws it through `s3dVideo`; `GameEngine` overrides it
with an empty method. ARM's recovered frame path does not call it. A320 `Engine_RenderFrame` instead
dispatches the slot after presentation, but the override is still empty, so there is no visible output.
The field is not initialized or updated in this build. See `symbian3rd_debug.md`.

### Game-specific ownership points

| Offset | Object |
|---:|---|
| `+0xa4` | `Scene *` (`pScene`) to 0x6b68-byte `Scene`, constructed by `0x0002a0f4`. |
| `+0xca28` | 0xcc-byte UI/renderable manager. |
| `+0xca2c` | 0x2ac-byte `MainUIDlg`. |
| `+0xca30` | In-game flag. |
| `+0xca34` | Menu-active flag. |
| `+0xca38`, `+0xca3c` | Two 0x30-byte font/string managers. |
| `+0xca40` | Embedded script engine. |
| `+0x106f0` | Language/resource-variant selector. |
| `+0x106f4`–`+0x106fc` | Three serialized game-state words. |
| `+0x11258` | `pRegistrationTexture` — registration `TextureRes *` (`void *` in Ghidra); see [registration record](../game/symbian3rd_license.md#registration-record). |

The remaining large game-state and embedded structures have not been assigned invented field names.
`../game/symbian3rd_game.md` now inventories the confirmed scene members, lifecycle methods,
`GameSI` binding, and full save schema. In particular, `GameEngine_BindSceneInterface`
(`0x00070464`) connects `GameSI` to the scene, player, unit manager, camera, UI, and engine
services, and `Scene_LoadSave` (`0x0002f864`) resumes after the 44-byte header rather than treating
that header as the complete save.

### Early initialization order

`AppUi_ConstructL` creates `GameView`; `GameView_ConstructL` creates the 320×240 descriptor and
`GameEngine`, invokes virtual `Init`, and then starts it. `GameEngine_Init` (`0x0006ebc0`) performs
the significant early work in this order:

1. Select the language/resource variant and open `res.spk`. Language 2 selects `uien` for base
   fonts, system strings, and state tables; other language values select `ui`. The portable
   application defaults to language 0 for the supplied English archive.
2. Construct/initialize the script engine and load `str.sdt` into the dialog manager.
3. Bind the renderer and screen blitter to the UI and initialize resource-name arrays.
4. Start the `0x11` frame interval.
5. Allocate both 0x30-byte `StringManager` objects and load the language-specific `basefont.sbn`
   into each.
6. Load `system.sbn` into the secondary manager, adding local glyphs and packed `VisString` records.
7. Bind both managers to the renderer texture, then construct and initialize `MainUIDlg` and its
   dialogs.
8. Load `state.sdt` and `message.sdt`, bind scene subsystems, and enter the non-game initial state.
   Configuration is loaded separately through the virtual `GameEngine_LoadConfigSdt` operation.

ARM stores status 3 on the common message-file failure path at `0x0006f2c4`. A320 `GameEngine_Init`
(`0x80a9eed4`) instead has a single normal zero return at `0x80a9f234` and no corresponding status-3
assignment, a confirmed startup-status delta.

The initial `MainUIDlg` update selects state index 7 with time/selection zero. This is the
handedness screen documented in `../formats/sdt_format.md`; it needs neither a BSP map nor the 3D
scene. Its labels and phone are palettized STX images, although SBN font initialization precedes
them. Acceptance proceeds through the logo/disclaimer states and the state-3 sound-enable prompt
before the main-menu backdrop appears.

## Frame lifecycle

`Engine_RunFrame` performs:

1. Acquire `VID_impl`’s back buffer through `s3dVideo` and bind it to the renderer. There is no native
   null-pointer early return.
2. Run `PreUpdate` when enabled.
3. Clear all seven queues and run `Update`.
4. Run `SubmitRenderables` when enabled.
5. Run `PrepareRender` when enabled.
6. Sort queues 0, 1, 3, 4, 5, and 6, render scene queues 0–5 in ascending queue-index order, then
   render overlay queue 6 and `PostRender`.
7. Present through `Renderer_Present` when enabled.
8. Run `PostUpdate` when enabled.
9. Update nonnull audio, complete `VID_impl::Update`, update input, and limit the frame rate. Native
   video update has no status test.

The original `Engine_Resume` tests the running flag as nonzero, unlike `Engine_Start`; this unusual
condition is retained in the portable reconstruction. Start and resume also rebind `ScreenBlitter`
to the renderer's current texture. Start clears all key state, and `Input_Update` clears only
`FIRSTDOWN` and `CLICK` at the end of each frame. `Engine_IsRunning` (`0x000f2d84`) returns the running word at `+0x08`; the native periodic app
callback checks it before each frame. Native focus loss invokes Suspend, while focus gain invokes
Start—not Resume—so restarting from the cleared running flag works. Native user event 1000 invokes
Resume separately. Native start/resume/suspend also notify the Symbian phone-services object at
Engine `+0x9c`; that platform service is outside the portable engine API. `EngineClock` provides the
microsecond limiter.

The reconstruction's default frame path retains that limiter. Its optional
`SetFrameLimitingEnabled(false)` application extension skips only sleeping and keeps clock anchors
current for later re-enablement. `NextRandomSeed` similarly defaults to `GetCurrentTime`; movie
recording/replay installs a host source so portable day/load reseeding points remain deterministic.
Neither hook changes ordinary engine behavior. See `replay_diagnostics.md`.

`InitializeGameState` (`0x00070ee0`) is the shared new-game/load/menu transition reset. It stores the
in-game word, enables actions 5, 6, 7, 1, 2, 3, and 4 in that order, updates scene/UI state, restarts
the 17 FPS interval, enables pre-update, prepare-render, and presentation, and finally clears global
ControlMap suppression. It does not reset the post-update or submit enables. The portable transition
wrappers reproduce these generic resets; concrete scene and UI work remains behind their hosts.

The final `DrawFPS` implementation at `Engine_DrawFPS` (`0x000f2c30`) formats the real-FPS field with
`"%d"` and draws it through `s3dVideo`; `GameEngine_DrawFPS` (`0x00070ab0`) is empty. ARM does not call
it in the recovered frame path, while A320 calls the empty override after presentation, producing no
visible output. The native field is not initialized or updated. The portable
`--show-fps` path is an opt-in application extension that directly invokes the reusable base helper;
default frames and the derived no-op remain faithful. See `symbian3rd_debug.md`.

## Render queues

The allocation at `Engine + 0x80` contains seven records of 0x194 bytes:

```text
u32 count
Renderable *entries[100]
```

Queues 0–5 are scene layers. Queue 6 is the overlay/UI queue. `RenderQueues_Submit` (`0x0001e044`)
inserts `entries[count] = renderable` and increments `count` while `count < 100` and drops further
entries once `count` reaches 100. It has neither a native queue-index bounds check nor a null-pointer
check on `renderable` (callers pass valid object pointers; `Sword_SubmitRenderables` passes its shadow
slot directly); portable invalid-index rejection and `RenderQueues::Submit` boolean return are host
boundaries.

`GameEngine_SubmitRenderables` (`0x000709e4`) calls `Scene_SubmitRenderables` (`0x0002f088`) on
`scene` (`GameEngine+0xa4`) when `inGame` (`GameEngine+0xca30`) is nonzero, then unconditionally calls
`RenderQueues_Submit` with the UI manager (`GameEngine+0xca28`) and queue index **6** at `0x00070a64`.
Raw instructions store constant `1` in the local flag at `[fp-0x14]` (`0x70a1c`); although `[scene+0x38]`
(`day`) is compared with `1` at `0x70a30`, the `bne #0x70a48` at `0x70a40` always jumps to the queue-6
submit block, making the `b #0x70a68` skip at `0x70a44` unreachable (Ghidra correctly marks `0x70a44` an
unreachable block). There is no `day > 1` suppression of queue-6 UI submission.

`RenderQueues_SortFrameQueues` (`0x000f37c4`) calls the native
quickSort for queues **0, 1, 3, 4, 5, and 6 only**. Queue 2 deliberately retains submission order,
and the overlay is sorted before scene rendering. With the frame path's `reverse=0`,
`Renderable_CompareLargerKeysFirst` (`0x000f77b0`) and native `Qsort` render larger signed
`Renderable + 0x04` keys first. `reverse!=0` selects `0x000f7844` and renders smaller keys first.
Equal-key order is the native quicksort/selection-sort permutation, not stable or `std::sort` order.
The portable pointer-array adapter applies that same algorithm to whole host pointers.

Recovered functions are `RenderQueues_Clear` `0x00031874`, `RenderQueues_SortQueue` `0x000f78d8`,
`RenderQueues_SortFrameQueues` `0x000f37c4`, `RenderQueues_RenderSceneQueues` `0x000f7994`, and
`RenderQueues_RenderOverlayQueue` `0x000f7a7c`. Scene rendering covers indices 0–5; overlay rendering
uses index 6.

## Object-to-pixel path

```text
GameEngine::SubmitRenderables
  Scene_SubmitRenderables / RenderQueues_Submit
  RenderQueues::Render*
    Object_Render
      Object_RenderNormal / Object_RenderSecondaryStreams / Object_RenderWireframe
        Renderer_DrawIndexed(Textured) / Renderer_DrawSequential
          Renderer_TransformVertex(Streams)
          Renderer_ClipAndRasterizeTriangle
            Raster_PrepareTriangle -> Raster_RasterizeTriangle (direct / >3 fan paths)
            or Raster_PrepareClippedPolygon -> Raster_RasterizePolygon (sVar1==3 polygon path)
              current RGB565/depth texture
  Renderer_Present
    Raster_Present
      active BasicShader::Render
        platform XRGB back buffer
  VID_impl::Update
```

`Renderer` owns a `Raster` at `+0x1a374`, a function-selection helper at `+0x1a378`, and its current
`Texture` at `+0x1a37c`. `Object_RenderNormal` supplies material state, the matrix palette, a vertex
buffer, an index buffer, primitive type, first index, and primitive count.

## Presenter identification

`Raster + 0x1a7c` is the active `BasicShader *`, not a separate unknown presenter class:

- `+0x1a80`: default 0x14-byte `BasicShader`;
- `+0x1a84`: 0x38-byte `FogShader`;
- `+0x1a7c`: active shader selected by `Raster_SelectShader` (`0x00031dc4`).

`BasicShader_Render` (`0x000aec98`) is the vtable `+0x08` routine
called by `Raster_Present`. `FogShader_Render` is `0x000af3e4`. `BasicShader_SetEnabled`
(`0x000aec50`) writes the shader field and changes zero to one.

Internal frame pixels use RGB565 in the low 16 bits and depth in the high 16 bits of each 32-bit
word. Presentation expands RGB565 to `0x00RRGGBB` without bit replication:

```c
xrgb = ((pixel & 0xf800) << 8) |
       ((pixel & 0x07e0) << 5) |
       ((pixel & 0x001f) << 3);
```

The default enabled traversal walks source pixels linearly while writing destination columns from
bottom to top. This unusual orientation is original behavior and is covered by the portable pixel
tests. SDL uses `SDL_PIXELFORMAT_XRGB8888` for the resulting words.

`FogShader` adds depth attenuation and a 16×16×16×16 RGB565 interpolation table.
`FogShader_BuildAttenuationTable` and `FogShader_BuildColorTable` recover that table-driven path.

## Portable ownership

`Reversed_Game/src/soft3d/` implements the reusable engine boundaries; `SceneHost`, `GameplayHooks`,
and `ScriptInterface` are implemented by the application's concrete `game::Scene` and `game::GameSI`.
Renderer behavior is owned by `symbian3rd_raster.md`, formats by the corresponding format documents,
and platform video by `symbian3rd_video.md`.
## Verification

Verification: `seven_days_game`, [`test_raster.cpp`](../../Reversed_Game/tests/test_raster.cpp); native evidence and dispositions: [P06](../status/parity/P06.md); current matrix: [recorded baseline](../status/human_validation.md#recorded-reproduction-baseline).

## Parity native behavior

These scoped native-behavior records belong to the parity rows in `../status/parity/P06.md`. Dispositions and tests are not repeated here.

| ID | Scoped native behavior and branches |
|---|---|
| <a id="p06-a01"></a>**P06-A01** | ARM stores running=0, four hook halfwords=1 and presentation=1; allocates seven zeroed 0x194-byte queue records and reads initial tick. GameEngine destructor unloads scene before destroying owned subsystems. |
| <a id="p06-a02"></a>**P06-A02** | Start acts only when running==0; Suspend only when nonzero; Resume unusually acts only when running!=0. Video, back-buffer, blitter, running and audio order matches; Start clears keys. |
| <a id="p06-a03"></a>**P06-A03** | Back buffer, pre-update, clear+Update, submit, prepare, sort/render, post-render, conditional present, post-update, nonnull audio, video, input, limiter. No native null/status early exits or FPS call. |
| <a id="p06-a04"></a>**P06-A04** | Positive target FPS stores target and unsigned `1000000/fps`; 17 gives 58823. Limiter wraps 32-bit subtraction, signed-negative skip, unsigned interval compare, sleep remainder, fresh +0xc tick. |
| <a id="p06-a05"></a>**P06-A05** | Native target FPS zero reaches the imported unsigned-division runtime; the result/exception is not in `out.bin`. |
| <a id="p06-a06"></a>**P06-A06** | Base formats stale +0x18 at (width-20,10); derived native override is empty. ARM RenderFrame does not call it; A320 calls the empty override after presentation, producing no visible output. |
| <a id="p06-a07"></a>**P06-A07** | Opens archive, initializes script/UI/fonts/state, reads two 0x100-byte message chunks, binds scene, calls `InitializeGameState(0,0)`. Shutdown unloads level and deletes owned scene/UI objects. |
| <a id="p06-a08"></a>**P06-A08** | Menu camera update precedes in-game script+Scene update or non-game UI input. PostUpdate/PostRender are in-game gated; scene submission precedes overlay UI; native Update and PostRender callees are empty. PrepareRender selects in-game or active-menu scene work and always prepares About model. |
| <a id="p06-a09"></a>**P06-A09** | Shared transition reset enables actions 5,6,7,1,2,3,4, restores 17 FPS, pre-update, prepare and presentation, then clears global ControlMap suppression; it does not reset post-update/submit. |
| <a id="p06-a10"></a>**P06-A10** | Seven 0x194-byte records; count 0–99 accepted, 100 drops. Clear indices 0–6. Render scene 0–5 then separate overlay 6, each entry 0..count-1. |
| <a id="p06-a11"></a>**P06-A11** | Sort call indices are exactly 0,1,3,4,5,6: queue 2 is unsorted and overlay 6 is sorted. reverse=0 yields larger signed keys first; reverse!=0 smaller first. Native Qsort fixes equal-key permutations. |
| <a id="p06-a12"></a>**P06-A12** | Native load-slot wrapper resets player/script/camera/header-derived state and returns 1; HasSaveSlots probes slots 1–3 and closes first success; orientation updates renderer then ControlMap. |
| <a id="p06-d01"></a>**P06-D01** | Native constructs fixed 320×240 descriptor/GameEngine, calls virtual Init, then LoadConfigSdt, then starts engine timer path. Config is not loaded inside GameEngine_Init. |
| <a id="p06-d02"></a>**P06-D02** | Native periodic callback checks nonnull engine and running word, resets inactivity, calls exactly one Engine_RunFrame, returns 1 even when skipped. Timer Start calls Engine_Start and starts periodic source. |
| <a id="p06-d03"></a>**P06-D03** | Native event 10=FocusLost→timer cancel+virtual Suspend; 11=FocusGained→Engine_Start+timer restart; 1000=User→running-only Resume. Base UI handler always follows. Portable focus gain additionally resumes the audio stream that its Suspend paused. |
| <a id="p06-d04"></a>**P06-D04** | Native view destruction suspends a running engine, deletes engine/timer; menu exit saves configuration. Host quit uses running flag/event loop and explicit teardown. |
| <a id="p06-d05"></a>**P06-D05** | Native logical framebuffer is 320×240; handedness drives native shader orientation. Portable explicit portrait/landscape and automatic portrait-handedness→landscape are host presentation policies over the same pixels. |
| <a id="p06-d06"></a>**P06-D06** | Native opens res.spk during GameEngine_Init. Host resolves explicit path, executable-adjacent archive, then known working-directory candidates and initializes with actual archive bytes. |
| <a id="p06-d07"></a>**P06-D07** | Desktop-only options control renderer, scale, orientation, resources, audio, FPS text, new-game skip and frame termination. Defaults preserve normal native startup path. |
