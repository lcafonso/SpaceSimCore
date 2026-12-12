import unreal

# Creates the project's World Partition test map if it does not exist.
# Run through Tools/CreateWorldPartitionMap.ps1 with the Unreal Editor closed.

ASSET_PATH = "/Game/Maps/L_SpaceTest"

if unreal.EditorAssetLibrary.does_asset_exist(ASSET_PATH):
    unreal.log("Map already exists: " + ASSET_PATH)
else:
    level_editor = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    if not level_editor:
        raise RuntimeError("LevelEditorSubsystem is unavailable")

    created = level_editor.new_level(ASSET_PATH, True)
    unreal.log("new_level returned: {}".format(created))
    if not created:
        raise RuntimeError("Failed to create partitioned level: " + ASSET_PATH)

    saved = level_editor.save_current_level()
    unreal.log("save_current_level returned: {}".format(saved))
    if not saved:
        raise RuntimeError("Failed to save partitioned level: " + ASSET_PATH)

unreal.log("DONE: World Partition map is ready at " + ASSET_PATH)
