# MobyGame Code Repository

This repository is intentionally limited to project code, configuration, scripts, and project-level plugin source.

## Included

- `Source/`
- `Config/`
- `Platforms/`
- `Plugins/*` source, resources, and `.uplugin`
- `Server/` startup scripts
- `MobyGame.uproject`
- root-level project scripts and text configuration files

## Excluded

- `Content/`
- `Binaries/`
- `Intermediate/`
- `Saved/`
- `DerivedDataCache/`
- IDE state such as `.vs/` and `.idea/`
- local scratch data under `User/`

## External Dependencies Not Tracked Here

This project currently depends on engine-level customizations under the local Unreal Engine 5.1 source build:

- `Engine/Plugins/MOBAPlus/...`
- `Engine/Source/Programs/MOBAPlus/...`
- `Engine/Programs/CenterServer/...`
- `Engine/Programs/DBServer/...`
- `Engine/Programs/GateServer/...`
- `Engine/Programs/LoginServer/...`
- `Engine/Programs/MobaDSGuardGatewayServer/...`

Those engine-side files are required for the current environment but are not versioned in this repository.

## Asset Backup

`Content/` is excluded from Git on purpose. Maintain it with a separate backup strategy.
