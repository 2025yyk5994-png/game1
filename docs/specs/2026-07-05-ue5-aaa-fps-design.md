# Unreal Engine 5 AAA-Style FPS Vertical Slice Design

## Summary

Build a standalone Unreal Engine 5 PC first-person shooter vertical slice with AAA-style realistic military presentation. The target is inspired by modern cinematic tactical shooters in quality, pacing, weapon feel, lighting, and material treatment, without copying any Call of Duty assets, names, characters, maps, UI, audio, or branded elements.

The first version is a focused, playable slice rather than a full campaign or multiplayer product. It should prove the core experience: realistic first-person movement, a polished weapon loop, a high-fidelity training warehouse/range, responsive hit feedback, and strong audiovisual impact.

## Confirmed Scope

- Platform: standalone PC game prototype in Unreal Engine 5.
- Camera: first-person only.
- Visual goal: AAA-style realistic tactical FPS.
- First playable environment: one enclosed training warehouse or firing range.
- Weapon scope: one modern tactical rifle.
- Target scope: one enemy or target type, initially a tactical training dummy or simple AI target.
- Gameplay goal: clear targets, survive a short encounter, or complete a scored training run.
- Out of scope for the first slice: multiplayer, campaign narrative, open-world maps, weapon inventory, mobile or WeChat mini-program deployment, licensed franchise content, and full COD-level production volume.

## Experience Goals

The game should feel grounded, heavy, and immediate:

- Weapon handling has recoil, muzzle climb, fire cadence, reload timing, and aim-down-sights feedback.
- Shots produce muzzle flash, brief light, smoke, shell ejection, bullet impact decals, and material-specific hit effects.
- The scene feels physical through concrete, metal, wood, fabric, dust, grime, edge wear, and directional lighting.
- Feedback is readable: crosshair or sight alignment, hit confirmation, health or damage feedback, target reactions, and end-of-run result.
- The first slice should prioritize quality over breadth.

## Technical Direction

Start from Unreal Engine 5's first-person template and build a PC vertical slice. Use Blueprint for fast iteration and keep gameplay systems modular enough to move hot paths or stable systems into C++ later.

Recommended UE5 features:

- Enhanced Input for movement, looking, firing, aiming, reloading, sprinting, and interaction.
- First-person camera with weapon mesh, aim offsets, recoil curves, and camera shake.
- Line trace or projectile weapon logic for the first rifle, selected based on feel during implementation.
- Niagara for muzzle flash, smoke, sparks, dust, and shell ejection effects.
- Decals for bullet holes and impact marks.
- Lumen or a mixed baked/dynamic lighting setup, depending on performance.
- Post Process Volume for color grading, vignette, exposure, contrast, light bloom, and subtle depth of field.
- Sound cues or MetaSounds for firing, reloads, impacts, footsteps, and indoor reverb.

## System Boundaries

### Player Controller

Owns player movement, looking, crouch or sprint if included, aim-down-sights state, camera feedback, and input routing to the weapon system.

### Weapon System

Owns weapon configuration and runtime state:

- Magazine size and reserve ammo.
- Fire rate and fire mode.
- Recoil and spread.
- Reload timing.
- Muzzle transform.
- Hit detection.
- Muzzle flash, shell ejection, sound, and camera shake triggers.

The first version only needs one rifle, but the data should be represented cleanly so a second weapon can be added later without rewriting the loop.

### Target System

Owns target health, hit zones, reactions, scoring, and death or disabled state.

The first target type is a tactical dummy or simple hostile training target. It should support head and torso hit zones. Simple AI movement can be added only after the static or scripted target loop feels good.

### Level System

Owns the training warehouse or firing range:

- Spawn points for the player and targets.
- Cover pieces such as crates, barriers, metal dividers, concrete pillars, and sandbags.
- Lighting fixtures and cinematic composition.
- Impact-friendly surfaces for decals and particles.

### Game Mode And UI

Owns run state:

- Start run.
- Track remaining targets or score.
- Track player health if enemies can attack.
- End run and show result.

UI should be minimal and tactical: ammo, health, target count, timer or score, and result summary.

## Art Direction

The project should use original realistic military-style art. It should not reproduce COD maps, UI, sounds, characters, weapon branding, or exact franchise iconography.

### Environment Modeling

The first environment is a realistic indoor training warehouse or firing range:

- Concrete floor and walls.
- Metal beams, sheet metal, railings, and dividers.
- Wood crates, cargo pallets, barrels, sandbags, warning stripes, and target lanes.
- Grime, dust, scratches, bullet marks, worn paint, and edge wear.
- Realistic scale and readable lanes for FPS movement.

### Weapon Modeling

Create one modern tactical rifle with:

- Receiver, barrel, handguard, rail system, magazine, grip, stock, charging handle, and sight.
- First-person model quality as the priority.
- Realistic materials: metal, polymer, rubber, glass, worn edges, fingerprints, subtle oil and dust.
- Reload and firing animations that sell weight and mechanical motion.

### Target Modeling

Start with a tactical training dummy or armored target:

- Head and torso hit zones.
- Visible armor plate or target markings.
- Damage or disabled state.
- Optional short stagger animation or mechanical fall.

### Materials

Use PBR material principles:

- Metalness and roughness separation.
- Normal maps for surface detail.
- Dirt, scratches, edge wear, stains, and grime masks.
- Material-specific impact effects for concrete, metal, wood, and fabric.

### Lighting And Post

Use a cinematic tactical look:

- Cool ambient fill with warmer overhead or side practical lights.
- Strong contrast without crushing gameplay readability.
- Muzzle flash as a short dynamic light event where performance allows.
- Subtle bloom, vignette, contrast, color grading, and exposure control.
- Minimal depth of field so aiming remains readable.

### Effects And Audio

Effects:

- Muzzle flash.
- Smoke puff after firing.
- Shell ejection.
- Bullet holes and impact decals.
- Concrete dust, metal sparks, and wood splinters.
- Light camera shake on firing and damage.

Audio:

- Layered indoor rifle shot with tail/reverb.
- Mechanical reload sounds.
- Footsteps on concrete.
- Impact sounds by material.
- Target hit confirmation.
- Low-level warehouse ambience.

## Gameplay Loop

1. Player starts in the training area.
2. Targets spawn or become active.
3. Player moves, aims, fires, and reloads.
4. Hits apply damage, spawn impact effects, and update score or target state.
5. Targets are cleared or the player fails the run.
6. Result screen shows time, score, accuracy, and cleared targets.

## Error Handling And Edge Cases

- Firing with an empty magazine plays an empty click and does not spawn hit effects.
- Reload is blocked when magazine is full or reserve ammo is empty.
- Reload cannot duplicate ammo if interrupted.
- Targets cannot be scored twice after disabled.
- Impact decals should expire or pool to avoid performance degradation.
- Particle and sound effects should be pooled or rate-limited under rapid fire.
- Player cannot leave the intended playable area.

## Performance Targets

The first slice is PC-first and should target a stable interactive frame rate on a midrange gaming PC. Visual quality is the priority, but the scene should remain bounded:

- One compact map.
- One weapon.
- One target type.
- Limited dynamic lights.
- Bounded decals and particles.
- Texture sizes chosen intentionally for first-person visibility and memory.

If the slice later needs web or mini-program deployment, it should be treated as a separate low-spec adaptation, not as the same build target.

## Testing Plan

Functional tests are mostly manual and editor-based for this first Unreal prototype:

- Verify movement, look, aim, fire, reload, empty magazine, and ammo accounting.
- Verify hit detection for head, torso, and misses.
- Verify disabled targets cannot be scored repeatedly.
- Verify decals and effects spawn on the correct surfaces.
- Verify run start, score update, run end, and result UI.
- Verify lighting and post process remain readable in combat.
- Verify performance with repeated firing and many decals.

## Milestones

### Milestone 1: Greybox Playable

- UE5 project created from FPS template.
- Training map greybox.
- One rifle placeholder.
- Movement, aim, fire, reload, and target hit loop.

### Milestone 2: Combat Feel

- Recoil, camera shake, ADS tuning, muzzle flash, impact effects, and reload timing.
- Static or simple scripted target behavior.
- Score and result UI.

### Milestone 3: Visual Slice

- Finalized small environment art pass.
- First-person rifle model and materials.
- Target model and damage state.
- Lighting, post process, particles, decals, and audio pass.

### Milestone 4: Polish And Packaging

- Performance pass.
- Bug fixes.
- Tuned pacing and target placement.
- Packaged Windows build.

## Open Assumptions

- The initial deliverable is a design and implementation plan, not a finished UE5 binary inside the current WeChat mini-program repository.
- The user wants visual fidelity prioritized over broad feature count.
- Third-party marketplace assets may be acceptable if they are legally licensed, but original or properly licensed assets must replace any placeholder content before distribution.
