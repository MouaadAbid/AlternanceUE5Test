# Enhanced Input — Drone (Editor setup)

This project expects these Content assets:

| Asset | Path |
|-------|------|
| `IA_MoveForward` | `/Game/Input/Actions/IA_MoveForward` |
| `IA_MoveRight` | `/Game/Input/Actions/IA_MoveRight` |
| `IA_MoveUp` | `/Game/Input/Actions/IA_MoveUp` |
| `IA_RotateYaw` | `/Game/Input/Actions/IA_RotateYaw` |
| `IMC_Drone` | `/Game/Input/IMC_Drone` |

## Fast path (recommended)

1. Open `AlternanceUE5Test.uproject` in **Unreal Engine 5.7.4**.
2. Enable plugins if prompted: **Enhanced Input**, **Python Editor Script Plugin**, **Editor Scripting Utilities**.
3. Restart the editor if plugins were just enabled.
4. Window → **Developer Tools** → **Output Log**.
5. In the command box at the bottom of Output Log, run:

```
py "Scripts/CreateDroneEnhancedInputAssets.py"
```

   If that path fails, use the absolute path:

```
py "/home/mouaadabid/AlternanceUE5Test/Scripts/CreateDroneEnhancedInputAssets.py"
```

6. Confirm Content Browser shows `/Game/Input/...` assets.
7. Continue with **Manual Editor configuration** below from step **B** (Project Settings check) and **D** (Blueprint assignment) — the script already creates actions + mappings (step C).

## Manual Editor configuration (every step)

### A. Open project & plugins

1. Launch **Epic Games Launcher** → **Unreal Engine 5.7.4** → Open `AlternanceUE5Test.uproject`  
   (or right-click the `.uproject` → Switch Unreal Engine version → 5.7 → open).
2. If C++ compile is required, let the editor build the module (Visual Studio / Rider / Make on Linux).
3. Edit → **Plugins**.
4. Search **Enhanced Input** → ensure **Enabled** is checked.
5. Search **Python Editor Script Plugin** → Enabled (for the generator script).
6. Search **Editor Scripting Utilities** → Enabled.
7. If any plugin was changed → **Restart Now**.

### B. Project Settings → Input (Enhanced Input classes)

1. Edit → **Project Settings**.
2. Left sidebar → **Engine** → **Input**.
3. Under **Default Classes**:
   - **Default Player Input Class** = `EnhancedPlayerInput`
   - **Default Input Component Class** = `EnhancedInputComponent`
4. Close Project Settings.  
   (`Config/DefaultInput.ini` already sets these; this step verifies them in the UI.)

### C. Create Input Actions (4 assets)

1. Content Browser → add folder `Content/Input`.
2. Inside `Input`, add folder `Actions`.
3. Right-click `Input/Actions` → **Input** → **Input Action** → name it `IA_MoveForward`.
4. Open `IA_MoveForward`:
   - **Value Type** = `Axis1D (float)`
   - Leave Triggers empty (default Down/tick is fine for continuous axis via key scale)
   - Save (Ctrl+S).
5. Duplicate or create new Input Action → `IA_MoveRight` → **Value Type** = `Axis1D (float)` → Save.
6. Create `IA_MoveUp` → **Value Type** = `Axis1D (float)` → Save.
7. Create `IA_RotateYaw` → **Value Type** = `Axis1D (float)` → Save.

### D. Create Input Mapping Context + bind keys

1. Right-click `Content/Input` → **Input** → **Input Mapping Context** → name `IMC_Drone`.
2. Open `IMC_Drone`.
3. Click **+** on **Mappings** to add rows (one row per key, not per action only).

#### D1. IA_MoveForward

| Key | Modifier | Result |
|-----|----------|--------|
| `W` | (none) | +forward |
| `S` | **Negate** | -forward |
| Gamepad Left Stick **Y** | (optional) | forward/back |

How to add Negate on `S`:
1. Add mapping row → Action = `IA_MoveForward` → Key = `S`.
2. Expand the mapping → **Modifiers** → **+** → choose **Negate**.

#### D2. IA_MoveRight

| Key | Modifier | Result |
|-----|----------|--------|
| `D` | (none) | +right |
| `A` | **Negate** | -right |
| Gamepad Left Stick **X** | (optional) | strafe |

#### D3. IA_MoveUp

| Key | Modifier | Result |
|-----|----------|--------|
| `Space Bar` | (none) | ascend |
| `Left Control` | **Negate** | descend |

#### D4. IA_RotateYaw

| Key | Modifier | Result |
|-----|----------|--------|
| `E` | (none) | yaw + |
| `Q` | **Negate** | yaw - |
| `Mouse X` | optional **Scalar** (e.g. 0.05) | mouse yaw |

4. Save `IMC_Drone`.

### E. Create Blueprint pawn & assign assets

1. Content Browser → folder `Content/Blueprints` (create if needed).
2. Right-click → **Blueprint Class** → expand **All Classes** → search `DronePawn` → select **DronePawn** → name `BP_DronePawn`.
3. Open `BP_DronePawn`.
4. In **Details** (Class Defaults) — **required** (no runtime path loading):
   - **Input → Mapping Context** = `IMC_Drone`
   - **Input → Move Forward Action** = `IA_MoveForward`
   - **Input → Move Right Action** = `IA_MoveRight`
   - **Input → Move Up Action** = `IA_MoveUp`
   - **Input → Rotate Yaw Action** = `IA_RotateYaw`
5. (Optional) **Components → Mesh** → assign a Static Mesh (e.g. `Shape_Cube` or a drone mesh).
6. Compile → Save.

### F. Game Mode & default pawn

1. Right-click `Content/Blueprints` → Blueprint Class → **Game Mode Base** → `BP_DroneGameMode`  
   (or use C++ `ADroneGameMode` once added).
2. Open it → **Default Pawn Class** = `BP_DronePawn`.
3. Edit → **Project Settings** → **Maps & Modes**:
   - **Default Modes → Default GameMode** = `BP_DroneGameMode` (or C++ DroneGameMode).
4. Create/open a level `Content/Maps/L_DroneArena`, place a **Player Start**, save.
5. Project Settings → Maps & Modes → **Editor Startup Map** / **Game Default Map** = `L_DroneArena`.

### G. Play test

1. Open `L_DroneArena`.
2. Click **Play** (PIE).
3. Verify:
   - `W/S` → forward/back
   - `A/D` → strafe
   - `Space` / `Left Ctrl` → up/down
   - `Q/E` → yaw
4. If nothing moves:
   - Confirm Enhanced Input default classes (section B).
   - Confirm IMC + IA assigned on pawn (section E).
   - Confirm GameMode Default Pawn is `BP_DronePawn`.
   - Output Log: look for Enhanced Input / missing asset warnings.

## Binding summary (cheat sheet)

```
IMC_Drone
 ├─ IA_MoveForward  → W (+), S (Negate)
 ├─ IA_MoveRight    → D (+), A (Negate)
 ├─ IA_MoveUp       → Space (+), Left Ctrl (Negate)
 └─ IA_RotateYaw    → E (+), Q (Negate) [, Mouse X]
```

C++ binds these actions in `ADronePawn::SetupPlayerInputComponent` and applies motion in `Tick` with `DeltaTime`.
