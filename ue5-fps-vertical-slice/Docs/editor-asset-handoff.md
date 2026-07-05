# Editor Asset Handoff

The source skeleton for the first-person player is in C++, but the Unreal Editor assets below still need to be created manually. Do not fabricate binary `.uasset` files outside the editor.

## Input Assets

Create these Enhanced Input assets:

- `Content/AAA/Input/IA_Move.uasset`
- `Content/AAA/Input/IA_Look.uasset`
- `Content/AAA/Input/IA_Fire.uasset`
- `Content/AAA/Input/IA_Reload.uasset`
- `Content/AAA/Input/IA_Aim.uasset`
- `Content/AAA/Input/IMC_Player.uasset`

Recommended action setup:

| Asset | Value type | Suggested triggers |
| --- | --- | --- |
| `IA_Move` | Axis2D | None |
| `IA_Look` | Axis2D | None |
| `IA_Fire` | Boolean | Pressed/Started |
| `IA_Reload` | Boolean | Pressed/Started |
| `IA_Aim` | Boolean | Hold, with Started and Completed/Canceled events |

Recommended `IMC_Player` mappings:

| Input action | Keys |
| --- | --- |
| `IA_Move` | `W` = Y +1, `S` = Y -1, `D` = X +1, `A` = X -1 |
| `IA_Look` | Mouse X = X, Mouse Y = Y |
| `IA_Fire` | Left Mouse Button |
| `IA_Reload` | `R` |
| `IA_Aim` | Right Mouse Button |

## Blueprint Assets

Create these Blueprint assets:

- `Content/AAA/Blueprints/BP_PlayerCharacter.uasset`
- `Content/AAA/Blueprints/BP_Rifle.uasset`
- `Content/AAA/Blueprints/BP_TargetDummy.uasset`
- `Content/AAA/UI/WBP_HUD.uasset`

`BP_PlayerCharacter` should inherit from `AAAPlayerCharacter` and set these exposed defaults:

- `PlayerInputMappingContext` = `IMC_Player`
- `MoveAction` = `IA_Move`
- `LookAction` = `IA_Look`
- `FireAction` = `IA_Fire`
- `ReloadAction` = `IA_Reload`
- `AimAction` = `IA_Aim`
- `RifleClass` = `BP_Rifle`
- `HUDWidgetClass` = `WBP_HUD`

`BP_Rifle` should inherit from `AAAWeaponRifle`. The current C++ defaults provide a 30-round magazine and 90 reserve rounds. Add first-person mesh, muzzle, animation, sound, and any visual attachment offsets in the editor when those assets are available.

`BP_TargetDummy` should inherit from `AAATargetDummy`. Add the visible target mesh and collision in the editor. The target collision must block the `Visibility` channel so `AAAWeaponRifle::FireTraceFromView` can hit it with the rifle line trace. Use the planned target defaults: Health `100`, TorsoDamage `100`, and HeadScore `250`.

`WBP_HUD` must be created in the Unreal Editor as a Widget Blueprint child of `UAAAHUDWidget`. Do not fabricate this binary `.uasset` outside the editor.

Recommended HUD setup:

- Add three text widgets anchored bottom-right: ammo, score, and targets.
- Bind the ammo text to `GetAmmoText`.
- Bind the score text to `GetScoreText`.
- Bind the targets text to `GetTargetsText`.
- Add a small center crosshair using two thin white rectangles.
- Set `HUDWidgetClass` on `BP_PlayerCharacter` to `WBP_HUD`.

## Greybox Training Range

Create this map asset in the Unreal Editor:

- `Content/AAA/Maps/M_TrainingRange_Greybox.umap`

Do not fabricate this binary `.umap` outside the editor. The greybox should follow the Task 6 plan:

- Floor: 24m wide, 34m long, concrete placeholder material.
- Walls: 4m high perimeter, with no gaps beyond the intended entrance zone.
- Player start: 4m from the near wall, centered and facing downrange.
- Target lanes: three clear lanes at 12m, 18m, and 24m.
- Cover: two crate blocks on the left, two metal dividers on the right, and one central low barrier.
- Lighting: one skylight, six rectangular overhead lights, and one warm side light.

Place three `BP_TargetDummy` instances in the greybox map, one per lane. For each placed target, ensure the collision profile blocks `Visibility`. This is required because the native rifle hit loop traces on `ECC_Visibility` and only calls `AAATrainingRunGameMode::RegisterTargetHitOnTarget` when that trace resolves to an `AAATargetDummy`.

## GameMode Setup

Set the project or map GameMode to `AAATrainingRunGameMode` in the editor. `DefaultEngine.ini` now points the project default at this native GameMode.

Create or choose a Blueprint GameMode subclass, for example `Content/AAA/Blueprints/BP_TrainingRunGameMode.uasset`, based on `AAATrainingRunGameMode`. In that Blueprint GameMode, set Default Pawn Class to `BP_PlayerCharacter`, then set the project or map GameMode override to `BP_TrainingRunGameMode`. A map or project override that persists the same Default Pawn setting is also acceptable.

At runtime, `AAATrainingRunGameMode::BeginPlay` automatically counts every placed `BP_TargetDummy` / `AAATargetDummy` in the current world and starts the training run with that target count. If the map is not using `AAATrainingRunGameMode` or `BP_TrainingRunGameMode`, score and target count HUD updates will not run. If no targets are present, the run starts with zero targets and remains inactive.

This is required for the playable setup because `BP_PlayerCharacter` supplies the input actions, input mapping context, and rifle class references.

The native `AAAPlayerCharacter` remains a fallback C++ skeleton only. It can possess and bind safely, but it does not have the editor-assigned input assets or rifle Blueprint class needed for the complete playable configuration.
