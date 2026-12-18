"""
Headless UE 5.6 Python script to generate the default lit arena map
at /Game/Maps/L_OnigokkoArena so opening Onigokko.uproject and hitting Play
works immediately with zero manual editor setup.
"""

import unreal


def main():
    level_subsys = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    actor_subsys = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

    map_path = "/Game/Maps/L_OnigokkoArena"
    created = level_subsys.new_level(map_path)
    if not created:
        unreal.log_error(f"[create_arena_map] Failed to create level: {map_path}")
        raise SystemExit(1)

    # Spawn DirectionalLight (Sun)
    sun = actor_subsys.spawn_actor_from_class(
        unreal.DirectionalLight,
        unreal.Vector(0.0, 0.0, 800.0),
        unreal.Rotator(-50.0, -35.0, 0.0),
    )
    if sun:
        sun.set_actor_label("SunLight")

    # Spawn SkyLight for clean ambient fill
    sky = actor_subsys.spawn_actor_from_class(
        unreal.SkyLight,
        unreal.Vector(0.0, 0.0, 900.0),
        unreal.Rotator(0.0, 0.0, 0.0),
    )
    if sky:
        sky.set_actor_label("SkyLight")
        comp = sky.get_component_by_class(unreal.SkyLightComponent)
        if comp:
            comp.set_editor_property("real_time_capture", True)

    # Spawn SkyAtmosphere
    atmo = actor_subsys.spawn_actor_from_class(
        unreal.SkyAtmosphere,
        unreal.Vector(0.0, 0.0, 0.0),
        unreal.Rotator(0.0, 0.0, 0.0),
    )
    if atmo:
        atmo.set_actor_label("SkyAtmosphere")

    # Spawn PlayerStart for the Runner
    start = actor_subsys.spawn_actor_from_class(
        unreal.PlayerStart,
        unreal.Vector(-600.0, -600.0, 120.0),
        unreal.Rotator(0.0, 45.0, 0.0),
    )
    if start:
        start.set_actor_label("RunnerStart")

    saved = level_subsys.save_current_level()
    if not saved:
        unreal.log_error(f"[create_arena_map] Failed to save level: {map_path}")
        raise SystemExit(1)

    unreal.log(f"[create_arena_map] Successfully created and saved {map_path}")


main()
