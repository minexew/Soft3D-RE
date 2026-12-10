# PA parity: replay diagnostics evidence

**Covers:** current native-to-portable audit rows for replay diagnostics evidence.
**Read when:** auditing or changing this scope; read `../../conventions.md` once first.
**Read instead:** `INDEX.md` for routing/open items; linked subsystem docs for behavior.

## Audit rows

| ID | Native addr | Portable symbol/file | Disposition | Test/scenario | Open hypothesis | Evidence link |
|---|---|---|---|---|---|---|
| <a id="pa-rng01"></a>PA-RNG01 | `MyGameUnitMgr_ResetRandomSeed` `0x00043e38`; callers `Scene_LoadDay` `0x0002c3e0` and `GameEngine_LoadSaveSlot` `0x0007143c`; `Random_Next` `0x0009a29c` | `Scene::LoadDay`, `Scene::LoadSaveSlot`, `Engine::NextRandomSeed`, `src/game/Scene.cpp`, `SaveGame.cpp` | matches | `seven_days_movie` compares uninstrumented, recorded/traced, and replayed real frames, including a save-anchored load, over pixels, scene/player/input/position/RNG state. | Replay artifacts remain code/resource-dependent and do not prove original native equivalence. Per-episode dynamic branch accounting remains unresolved at P07-A16. | No Ghidra correction was needed.<br>[Native behavior](../../engine/replay_diagnostics.md#pa-rng01) |
| <a id="pa-audio01"></a>PA-AUDIO01 | `PlayerStateSet_CQTE_Update` `0x00036158`; native 400-sample/25 ms mixer path in `../engine/symbian3rd_audio.md` | `s3dAudioDevice::Update`, `src/soft3d/AudioDevice.cpp`; `EngineConfig::frameDrivenAudio` | intentional application policy difference | Frame-driven tests cover exact cumulative sample targets, completion and pause/resume; real baseline/record/replay and audible SDL movie smoke pass. V1 is rejected rather than treating its missing audio history as a seed record. | S3DM v2 synchronously mixes to `frames * 16000 / 17` during each active update. Normal non-movie worker behavior is unchanged; dummy output preserves logical audio under `--no-audio`. | No native correction: existing `Random_SetSeed` xref and QTE plate already establish the behavior.<br>[Native behavior](../../engine/replay_diagnostics.md#pa-audio01) |
