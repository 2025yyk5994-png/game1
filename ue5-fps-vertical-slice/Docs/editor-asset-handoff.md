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

`BP_PlayerCharacter` should inherit from `AAAPlayerCharacter` and set these exposed defaults:

- `PlayerInputMappingContext` = `IMC_Player`
- `MoveAction` = `IA_Move`
- `LookAction` = `IA_Look`
- `FireAction` = `IA_Fire`
- `ReloadAction` = `IA_Reload`
- `AimAction` = `IA_Aim`
- `RifleClass` = `BP_Rifle`

`BP_Rifle` should inherit from `AAAWeaponRifle`. The current C++ defaults provide a 30-round magazine and 90 reserve rounds. Add first-person mesh, muzzle, animation, sound, and any visual attachment offsets in the editor when those assets are available.

## GameMode Setup

Set the project or map GameMode to `AAATrainingRunGameMode` in the editor. The C++ constructor currently uses `AAAPlayerCharacter` as the default pawn.

After creating `BP_PlayerCharacter`, optionally set the GameMode Default Pawn Class to `BP_PlayerCharacter` if the Blueprint should be used instead of the C++ `AAAPlayerCharacter` default pawn.
