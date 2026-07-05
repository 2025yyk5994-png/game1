# Playtest Checklist

Use this checklist in Unreal Editor after the native code compiles and the required Blueprint/editor assets are created.

Before pressing Play, confirm the map uses `AAATrainingRunGameMode` or `BP_TrainingRunGameMode`. The training run auto-starts from the number of placed `BP_TargetDummy` actors in the current map.

## Controls

- [ ] WASD moves smoothly.
- [ ] Mouse look has no visible smoothing lag.
- [ ] Left mouse fires the rifle.
- [ ] Right mouse aims down sights with a narrower FOV.
- [ ] R reloads only when ammo is missing and reserve ammo exists.

## Combat

- [ ] Rifle starts with 30 rounds in the magazine and 90 reserve rounds.
- [ ] Empty magazine produces no hit or score change.
- [ ] Each target scores once.
- [ ] Score, ammo, and target count update during play.
- [ ] Bullet impact direction matches the camera center and HUD crosshair.

## Presentation

- [ ] HUD appears when `BP_PlayerCharacter` has `HUDWidgetClass` set to `WBP_HUD`.
- [ ] Ammo, score, and target text are legible against the greybox lighting.
- [ ] Center crosshair remains readable without obscuring targets.
- [ ] Muzzle flash is visible but does not obscure aiming.
- [ ] Camera shake is readable but not nauseating.
- [ ] Indoor shot audio has a short room tail.
- [ ] Bullet decals remain bounded during rapid fire.

## Performance

- [ ] Rapidly firing three magazines does not cause visible hitching.
- [ ] Lighting remains readable from the player start and all target lanes.
- [ ] HUD text updates do not cause visible frame spikes.

## HUD Flow

Open `M_TrainingRange_Greybox`, press Play, and verify:

- [ ] HUD appears.
- [ ] Initial target count matches the number of placed `BP_TargetDummy` actors.
- [ ] Ammo decreases on fire.
- [ ] Ammo updates on reload.
- [ ] Score changes after a target is disabled.
- [ ] Target count decreases after a target is disabled.
