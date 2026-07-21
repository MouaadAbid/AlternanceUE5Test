# AlternanceUE5Test — Drone contrôlable (UE 5.7.4 / C++)

Petit projet d’évaluation technique : un drone arcade pilotable en C++, dans un environnement simple, avec une architecture claire et facile à présenter en entretien.

## Description

- **Moteur** : Unreal Engine **5.7.4**
- **Langage** : C++
- **Gameplay** : déplacement 3D (avant / latéral / vertical) + lacet (yaw)
- **Input** : Enhanced Input
- **Objectif** : code propre, minimal, sans sur-ingénierie

## Architecture

```
Enhanced Input (IMC + IA_*)
        ↓
APlayerController (Enhanced Input subsystem)
        ↓
ADronePawn
  ├── UStaticMeshComponent (root)
  ├── USpringArmComponent
  └── UCameraComponent
        ↓
ADroneGameMode  →  DefaultPawn = ADronePawn
```

| Classe | Rôle |
|--------|------|
| `ADronePawn` | Mesh, caméra, binding input, mouvement (`DeltaTime`) |
| `ADroneGameMode` | Spawn du pawn par défaut |
| Assets EI | `IA_*` + `IMC_Drone` (créés dans l’éditeur / script Python) |

**Principe** : l’input stocke une *intention* ; le `Tick` applique le mouvement (indépendant du framerate).

Détail éditeur Enhanced Input : [`Docs/ENHANCED_INPUT_EDITOR_SETUP.md`](Docs/ENHANCED_INPUT_EDITOR_SETUP.md).

## Contrôles

| Action | Touches |
|--------|---------|
| Avant / arrière | `W` / `S` |
| Droite / gauche | `D` / `A` |
| Monter / descendre | `Espace` / `Ctrl gauche` |
| Lacet (yaw) | `E` / `Q` (souris X optionnelle) |

## Ouvrir avec Unreal Engine 5.7.4

1. Installer **UE 5.7.4** (Epic Games Launcher).
2. Clic droit sur `AlternanceUE5Test.uproject` → **Switch Unreal Engine version** → **5.7**.
3. Double-cliquer le `.uproject` (ou l’ouvrir depuis le Launcher).
4. Accepter la compilation du module C++ si demandé.
5. Vérifier les plugins : **Enhanced Input**, et pour le script d’assets : **Python Editor Script Plugin** + **Editor Scripting Utilities**.

## Compilation

**Windows**
1. Clic droit sur `AlternanceUE5Test.uproject` → **Generate Visual Studio project files**.
2. Ouvrir le `.sln` (Visual Studio ou Rider).
3. Configuration **Development Editor** | **Win64** → Build.

**Depuis l’éditeur**
- Rebuild du module après changement C++ (**Ctrl+Alt+F11** sur Windows).

**Ligne de commande (exemple, adapter les chemins)**

```bash
# Windows
"C:\Program Files\Epic Games\UE_5.7\Engine\Build\BatchFiles\Build.bat" AlternanceUE5TestEditor Win64 Development -Project="C:\path\AlternanceUE5Test.uproject" -WaitMutex

# Linux
/path/to/UE_5.7/Engine/Build/BatchFiles/Linux/Build.sh AlternanceUE5TestEditor Linux Development -Project="/path/AlternanceUE5Test.uproject"
```

## Lancer

1. Créer les assets Enhanced Input (script recommandé) :

```text
py "Scripts/CreateDroneEnhancedInputAssets.py"
```

(Output Log de l’éditeur — voir le doc Input.)

2. Créer `BP_DronePawn` (parent `DronePawn`) et y assigner `IMC_Drone` + les `IA_*`.
3. Assigner un mesh au composant **Mesh** (optionnel mais recommandé).
4. Créer une map (`Content/Maps/L_DroneArena`), placer un **Player Start**.
5. **Play** (PIE) ou lancer en standalone.

`DefaultGameMode` pointe déjà vers `ADroneGameMode` (`Config/DefaultEngine.ini`).

## Outils IA utilisés

- **Cursor** (agent de code) — génération / revue de l’architecture et du C++
- Modèle : **Cursor Grok 4.5**
- Pas de génération de `.uasset` binaires hors éditeur : assets Input via script Python UE ou création manuelle

## Décisions techniques

- **Pawn C++ léger** plutôt que véhicule Chaos / physique complexe
- **Enhanced Input** (standard UE5) plutôt que BindAxis legacy
- **Mouvement arcade** (`AddActorWorldOffset` + yaw) avec `DeltaTime`
- **Séparation intention / simulation** (callbacks EI → cache → `Tick`)
- **Références Input assignées en BP** (pas de `LoadObject` hardcodé)
- **Contexte de mapping** géré dans `NotifyControllerChanged` (ajout / retrait propre)
- Pas de réseau, GAS, ni AI — hors périmètre d’évaluation

## Limitations connues

- Pas de mesh / map livrés : à assigner / créer dans l’éditeur
- Les `.uasset` Enhanced Input ne sont pas versionnés : à générer (script ou manuel)
- Vol arcade uniquement (pas de portance, vent, batterie, collisions avancées)
- Caméra chase fixe (spring arm) : pas de freelook complet
- Sensibilité souris yaw dépend du modifier **Scalar** sur `Mouse X`
- Projet minimal : pas de HUD, ni tests automatisés

## Avant publication (checklist)

1. `git init` + premier commit (le dépôt n’est pas encore initialisé).
2. Vérifier que `.gitignore` exclut `Binaries/`, `Intermediate/`, `Saved/`, `DerivedDataCache/`.
3. Ouvrir le projet dans **UE 5.7.4** et confirmer la compile C++.
4. Exécuter `Scripts/CreateDroneEnhancedInputAssets.py` (ou créer les assets à la main).
5. Créer `BP_DronePawn`, assigner IMC + IA, mesh, map + Player Start.
6. Smoke test PIE (W/A/S/D, Space/Ctrl, Q/E).
7. Ne pas committer de secrets ; les `.uasset` Input peuvent être commités si tu veux un clone “prêt à jouer”.

---

*Évaluation technique — garder le projet simple, lisible et défendable à l’oral.*
