# Resolved first-room blocker (FR-001)

Historical record only. Current acceptance steps and open issues are in `../status/human_validation.md`.

| Packet field | Record |
|---|---|
| Severity / status | **P0; resolved.** The old failure is not an open blocker at the frozen revision. |
| Affected variant | Pre-`92e0cd7` faithful default with Chinese `res.spk`; reconstructed from the fix commit and native-derived regression, not rerun for this ledger. |
| Starting state | New game, no save and no debug intervention. |
| Reproduction | Start day 1, advance the introductory typewriter/dialog sequence through timed text 47, then attempt normal ground movement and Enter-driven pickup of the desk papers. |
| Last success | `day1/ep0` selected map 2008 and incremental SBP loading reached 100; introductory script commands executed. |
| First divergence | Timed UI incorrectly paused the unit manager and floor/BSP transcription errors prevented reliable grounded movement, so the required paper interaction could not be completed normally. Later follow-up defects could skip dialog 48 and jump directly to 72. |
| World/script IDs | Map 2008; `ep0`; paper document **1005**; map-spawned Pickable/PickTrigger unit **9999**; pickup title text 26; door **10057** to `ep2009`/map 2009; follow-up dialogs **48 then 72**. |
| Timing/replay/captures | No historical frame number, replay, screenshot, or video was preserved; default logging was NULL. Do not invent these fields. |
| Native anchors | `Bsp_Trace` `0x00011378`; `PhysicUnit_Update` `0x000e64b8`; `GameUIDlg_Update` `0x000566cc`; `MyGameUnitMgr_SpawnMapItems` `0x00047198`; trigger commands 159/161 at `0x0006934c`/`0x000694b8`. |
| Fix evidence | `92e0cd7` restored BSP leaf/solid fields and trace behavior and stopped timed messages pausing the manager. `d5e2fee5d` also corrected menu script suspension and HUD ordering. `TestRealStartupControlAndPickup` drives real `ep0`, timed text, unpaused manager, ground contact, movement, and item-1005 acquisition; the real pickup sequence verifies dialogs 48 then 72 and restored control. |
| Human result / evidence gap | The maintainer reports day 1's main path complete at the frozen revision, including normal first-room progression. FR-SMOKE-01 remains as a repeat/evidence checklist because no run ID and captures were supplied for this ledger; it is not an open first-room blocker. Phase-C continuous completion remains unproven. |


## Native/portable parity seed entries

These entries record only the named corrections and their scoped behavior. They do not classify every branch in the owning function.

| Entry | Native address / symbol | Portable symbol and file | Scoped behavior | Disposition | Regression / real-frame evidence | Remaining scope |
|---|---|---|---|---|---|---|
| FR-01 | `Bsp_FindLeaf` `0x001070c8`; serialized leaf `+0x0c/+0x0e` | `Bsp` loading/lookup, `src/soft3d/Bsp.cpp`, `BspCollision.cpp` | PVS cluster and solid contents occupy separate signed fields; collision must not key solidity off the cluster. | **corrected** (`92e0cd7`) | `soft3d_bsp`, `soft3d_units`, real map-2008 startup | Complete Session-09 audit still pending. |
| FR-02 | `Bsp_Trace` `0x00011378`; near/far recursion including parallel case at `0x00108f9c` | BSP trace routines, `src/soft3d/BspCollision.cpp` | Near/far fractions, hit/all-solid flags and parallel-plane near `0x10000` / far `0` follow ARM. | **corrected** (`92e0cd7`, `d5e2fee5d`) | `test_units.cpp`, real map-2019 exact native position/velocity, real startup ground contact | Other clipping/brush branches require Session 09. |
| FR-03 | `GameUIDlg_Update` `0x000566cc`; timed-message path | `GameUIDlg`/UI update and manager pause handling | Native timed messages do not pause the unit manager; intro simulation continues. | **corrected** (`92e0cd7`) | `TestRealStartupControlAndPickup` reaches timed text 47 with manager unpaused, then moves and acquires item 1005 | Full UI dispatcher audit belongs to Sessions 16/17. |
| FR-04 | `PhysicUnit_Update` `0x000e64b8`; `MoveSlide` `0x000e6b78`; `MoveSimple` `0x000e74b4` | `PhysicUnit`, `src/soft3d/Units.cpp` | Ground and movement trace roles remain distinct; physics bit `0x4` selects slide when set; wall results do not overwrite ground state. | **corrected** (`fa075e090`, `d5e2fee5d`) | Real map-2008 movement and map-2019 exact movement/pushing through `GameEngine::RunFrame` | Complete generic movement audit belongs to Session 09. |
| FR-05 | `SimpleScript` menu helpers `0x00061b94` / `0x00061b68` | `SimpleScript::SuspendForMenu` / `ResumeAfterMenu`; GameUI integration | Opening a newly acquired document suspends script tasks; close restores the prior state and follow-up text is not rejected by the menu guard. | **corrected** (`d5e2fee5d`) | Real map-2008 pickup: close document, dialog **48**, then **72**, then player control | Generic VM/task behavior remains Session 07. |
| FR-06 | `GameSI_SetActTriggerString` `0x000694b8` | GameSI command 161 and `ActTrigger` strings | Index 0/5 selects title; indices 1-4 select four choices. Shipped `ep2008` uses title 15, Yes 3, No 4. | **corrected** (`32255b974`) | `soft3d_ui`, `game_triggers`, real `ep2008` strings and persistence | Other ActTrigger branches remain Session 10. |
| FR-07 | `MyGameUnitMgr_SpawnMapItems` `0x00047198`; map-2008 item record | `MyGameUnitMgr` spawn and Pickable/PickTrigger creation | Real map 2008 creates unit 9999 with document 1005 and pickup title 26; pickup suppresses respawn. | **corrected** as an end-to-end path by the fixes above | Real engine input acquires 1005; `game_triggers`, `game_ui`, `game_save` cover spawn/reload behavior | Do not generalize this seed row to all maps/items. |
