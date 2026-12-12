# SpaceSimCore — AGENTS.md

Instruções compactas para sessões OpenCode neste repositório Unreal Engine 5.7 (C++).

## Contexto

- Caminho: `D:\Unreal Projects\SpaceSimCore`
- Motor: **Unreal Engine 5.7** (`D:\Program Files\Epic Games\UE_5.7`)
- Projeto: **C++** (`SpaceSimCore.uproject`), módulo runtime `SpaceSimCore`
- Mapa de trabalho: `Content/Maps/L_SpaceTest` (World Partition, criado com LWC ativo)
- `UnrealEditor-Cmd.exe`: `D:\Program Files\Epic Games\UE_5.7\Engine\Binaries\Win64\UnrealEditor-Cmd.exe`

## Comandos essenciais

| Finalidade | Comando |
|---|---|
| Inicializar Git LFS (local) | `git lfs install --local` |
| Baixar assets LFS após clone | `git lfs pull` |
| Gerar ficheiros de projeto C++ | `GenerateProjectFiles.bat -project="...\SpaceSimCore.uproject" -game` |
| Compilar target Editor | Visual Studio: `SpaceSimCoreEditor` |
| Criar mapa World Partition (headless) | `.\Tools\CreateWorldPartitionMap.ps1` |

## Gotchas verificados

- **Fechar o Unreal Editor** antes de executar `CreateWorldPartitionMap.ps1` (ficheiros bloqueados).
- Mapas World Partition geram muitos ficheiros em `Content/__ExternalActors__/` — todos cobertos por Git LFS via `.gitattributes`.
- `Binaries/`, `Intermediate/`, `Saved/`, `.vs/`, `*.sln` estão ignorados (`.gitignore`).
- `DefaultEngine.ini` pode ser alterado pelo Editor (ex.: `AndroidFileServer`, `HardwareTargeting`) — rever antes de commitar.
- **Large World Coordinates** está ativo por omissão em UE5.7 (`largeworldcoordinates="1"` no arranque).

## Estrutura de código (`Source/SpaceSimCore/`)

| Pasta | Conteúdo |
|---|---|
| `Ship/` | `SpaceShip` (pawn 6DOF, input legado) |
| `Core/` | `SpaceSimCoreGameModeBase` (DefaultPawn + HUD) |
| `UI/` | `SpaceHUD` (HUD de depuração) |
| `World/`, `Simulation/`, `Gameplay/`, `Save/`, `Data/` | pastas criadas, vazias (`.gitkeep`) |

## Configuração de input (`Config/DefaultInput.ini`)

Eixos mapeados: `MoveForward`, `StrafeRight`, `StrafeUp`, `Turn`, `LookUp`, `Roll` (teclado + mouse).

## Documentação (`Docs/`)

- `Vision.md`, `VerticalSlice.md`, `Architecture.md`, `TechnicalChecklist.md`, `Roadmap.md`, `Fase1.md`

## Fluxo de trabalho típico

1. Abrir o projeto no Editor (se precisar criar/alterar mapa World Partition, fechar primeiro).
2. Compilar no Visual Studio (`SpaceSimCoreEditor`).
3. Testar no Editor.
4. Commitar apenas código, docs e assets LFS. Nunca commitar `Binaries/`, `Intermediate/`, `Saved/`.

## Fase atual (Fase 1 — em andamento)

- Protótipo de voo 6DOF e escala espacial implementado em código.
- Falta: cena de teste espacial no Editor com marcadores a 1 km / 10 km / 100 km / 1 000 km e validação de precisão LWC.
- Próximo: origin rebasing / floating origin para distâncias > 10 000 km.
