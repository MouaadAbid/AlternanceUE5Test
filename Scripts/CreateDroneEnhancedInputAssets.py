"""
Create Drone Enhanced Input assets under /Game/Input.

Run inside Unreal Editor Output Log:
  py "Scripts/CreateDroneEnhancedInputAssets.py"

Creates:
  /Game/Input/Actions/IA_MoveForward
  /Game/Input/Actions/IA_MoveRight
  /Game/Input/Actions/IA_MoveUp
  /Game/Input/Actions/IA_RotateYaw
  /Game/Input/IMC_Drone
"""

import unreal


ACTIONS_PATH = "/Game/Input/Actions"
IMC_PATH = "/Game/Input"
IMC_NAME = "IMC_Drone"


def _ensure_folder(path: str) -> None:
    if not unreal.EditorAssetLibrary.does_directory_exist(path):
        unreal.EditorAssetLibrary.make_directory(path)


def _create_or_load_asset(asset_dir: str, asset_name: str, asset_class, factory):
    asset_path = f"{asset_dir}/{asset_name}"
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        unreal.log(f"[DroneInput] Using existing asset: {asset_path}")
        return unreal.EditorAssetLibrary.load_asset(asset_path)

    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    asset = asset_tools.create_asset(asset_name, asset_dir, asset_class, factory)
    if not asset:
        unreal.log_error(f"[DroneInput] Failed to create: {asset_path}")
        return None

    unreal.log(f"[DroneInput] Created: {asset_path}")
    return asset


def _create_axis1d_action(name: str):
    action = _create_or_load_asset(
        ACTIONS_PATH,
        name,
        unreal.InputAction,
        unreal.InputActionFactory(),
    )
    if not action:
        return None

    action.set_editor_property("value_type", unreal.InputActionValueType.AXIS1D)
    unreal.EditorAssetLibrary.save_loaded_asset(action)
    return action


def _clear_mappings(mapping_context) -> None:
    # Rebuild from scratch so re-running the script is idempotent.
    existing = list(mapping_context.get_editor_property("mappings"))
    for mapping in existing:
        action = mapping.get_editor_property("action")
        key = mapping.get_editor_property("key")
        if action:
            mapping_context.unmap_key(action, key)


def _map_key(mapping_context, action, key, negate: bool = False, scalar=None):
    mapping = mapping_context.map_key(action, key)
    modifiers = []

    if negate:
        modifiers.append(unreal.InputModifierNegate())

    if scalar is not None:
        scalar_mod = unreal.InputModifierScalar()
        scalar_mod.set_editor_property("scalar", unreal.Vector(scalar, scalar, scalar))
        modifiers.append(scalar_mod)

    if modifiers:
        mapping.set_editor_property("modifiers", modifiers)

    return mapping


def main() -> None:
    _ensure_folder("/Game/Input")
    _ensure_folder(ACTIONS_PATH)

    ia_forward = _create_axis1d_action("IA_MoveForward")
    ia_right = _create_axis1d_action("IA_MoveRight")
    ia_up = _create_axis1d_action("IA_MoveUp")
    ia_yaw = _create_axis1d_action("IA_RotateYaw")

    if not all([ia_forward, ia_right, ia_up, ia_yaw]):
        unreal.log_error("[DroneInput] Aborting: one or more Input Actions failed.")
        return

    imc = _create_or_load_asset(
        IMC_PATH,
        IMC_NAME,
        unreal.InputMappingContext,
        unreal.InputMappingContextFactory(),
    )
    if not imc:
        return

    _clear_mappings(imc)

    # Move forward / back
    _map_key(imc, ia_forward, unreal.Key.W)
    _map_key(imc, ia_forward, unreal.Key.S, negate=True)

    # Strafe right / left
    _map_key(imc, ia_right, unreal.Key.D)
    _map_key(imc, ia_right, unreal.Key.A, negate=True)

    # Ascend / descend
    _map_key(imc, ia_up, unreal.Key.SPACE_BAR)
    _map_key(imc, ia_up, unreal.Key.LEFT_CONTROL, negate=True)

    # Yaw (keyboard + mouse)
    _map_key(imc, ia_yaw, unreal.Key.E)
    _map_key(imc, ia_yaw, unreal.Key.Q, negate=True)
    _map_key(imc, ia_yaw, unreal.Key.MOUSE_X, scalar=0.05)

    unreal.EditorAssetLibrary.save_loaded_asset(imc)
    unreal.EditorAssetLibrary.save_directory("/Game/Input")

    unreal.log("[DroneInput] Done.")
    unreal.log("[DroneInput] Assign MappingContext + IA_* on BP_DronePawn (Input category).")


if __name__ == "__main__":
    main()
