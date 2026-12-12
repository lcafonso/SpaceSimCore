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

## Estrutura de código

| Local | Conteúdo |
|-------|----------|
| `Source/SpaceSimCore/` | Módulo de jogo (GameMode, HUD, mapa padrão) |
| `Source/Plugins/SpaceSimCommon/` | Tipos, tags e subsistemas compartilhados (antes "Core", renomeado para evitar conflito com o modulo interno da UE) |
| `Source/Plugins/Spaceflight/` | Sistema genérico de voo 6DOF |
| `Source/Plugins/CelestialBodies/` | Planetas, luas, gravidade |
| `Source/Plugins/Economy/` | Moedas, facções, mercado, missões |
| `Source/Plugins/Dialogue/` | Diálogos e interação com NPCs |
| `Source/Plugins/Characters/` | Personagens, animações, skeletons |
| `Source/Plugins/Ships/` | Modelos de nave, stats, blueprints concretos |
| `Source/SpaceSimCore/World/` | `SpaceTestMarker`, `SpaceScaleValidator` (validação LWC) |

## Plugins UE (reutilizáveis)

Cada plugin em `Source/Plugins/<Nome>/` tem o seu próprio `.uplugin`, `Build.cs`, `Public/` e `Private/`. Registados em `SpaceSimCore.uproject > Plugins`.

**Interface de voo:** `ISpaceflightPawn` (em `Source/Plugins/Spaceflight/Public/`). O `GameMode` e o `HUD` dependem desta interface, nao de classes concretas de nave, permitindo trocar a implementacao de voo sem tocar no jogo principal.

**Regra de dependência:** nenhum header `Public` de um plugin inclui headers de outro plugin. Comunicação via `UInterface`, subsistemas e delegates.

## Configuração de input (`Config/DefaultInput.ini`)

Eixos mapeados: `MoveForward`, `StrafeRight`, `StrafeUp`, `Turn`, `LookUp`, `Roll` (teclado + mouse).

## Documentação (`Docs/`)

- `Vision.md`, `VerticalSlice.md`, `Architecture.md`, `TechnicalChecklist.md`, `Roadmap.md`, `Fase1.md`, `Modularity.md`

## Fluxo de trabalho típico

1. Abrir o projeto no Editor (se precisar criar/alterar mapa World Partition, fechar primeiro).
2. Compilar no Visual Studio (`SpaceSimCoreEditor`).
3. Testar no Editor.
4. Commitar apenas código, docs e assets LFS. Nunca commitar `Binaries/`, `Intermediate/`, `Saved/`.

## Fase atual (Fase 1 — em andamento)

- Estrutura modular criada (plugins Core, Spaceflight, CelestialBodies, Economy, Dialogue, Characters, Ships).
- `SpaceShip` existe em `Source/SpaceSimCore/Ship/` (original, usado pelo GameMode) e em `Source/Plugins/Spaceflight/` (nova versão modular).
- Falta: colocar o `SpaceScaleValidator` no mapa `L_SpaceTest` e executar os testes de validação LWC.
- Próximo: migrar `GameMode`/`HUD` para depender de interfaces do plugin `Spaceflight`; origin rebasing > 10 000 km.
