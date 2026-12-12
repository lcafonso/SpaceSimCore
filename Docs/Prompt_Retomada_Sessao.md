# Prompt — Retomada de sessão SpaceSimCore (UE 5.7, C++)

## Contexto da sessão anterior

Projeto: `D:\Unreal Projects\SpaceSimCore` (Unreal Engine 5.7, C++).
Mapa de trabalho: `Content/Maps/L_SpaceTest` (World Partition, LWC ativo, mapa padrão).
Motor: `D:\Program Files\Epic Games\UE_5.7`.

## Estado atual do código

### Módulo de jogo (`Source/SpaceSimCore/`)
- `Core/SpaceSimCoreGameModeBase.*` — DefaultPawn = `ASpaceShip`, HUD = `ASpaceHUD`. Tem `FlightPawnClass` e `GetFlightPawnInterface()`.
- `UI/SpaceHUD.cpp` — usa `ISpaceflightPawn` (interface do plugin Spaceflight) com fallback para `APawn` genérico.
- `World/SpaceTestMarker.*` — ator marcador individual (billboard, distância em km, direção).
- `World/SpaceScaleValidator.*` — ator que spawn 4 marcadores (1/10/100/1000 km) na origem e valida precisão LWC (double vs float).

### Plugins UE (`Source/Plugins/`)
Todos registados em `SpaceSimCore.uproject > Plugins`:
| Plugin | Pasta | Depende de | Responsabilidade |
|--------|-------|------------|------------------|
| SpaceSimCommon | `Source/Plugins/SpaceSimCommon/` | — | Tipos, tags (`SpaceSimTypes.h`), `EShipState`, `FLWCValidationResult` |
| Spaceflight | `Source/Plugins/Spaceflight/` | SpaceSimCommon | Voo 6DOF genérico (`ASpaceShip` implementa `ISpaceflightPawn`) |
| CelestialBodies | `Source/Plugins/CelestialBodies/` | SpaceSimCommon | Planetas, luas, gravidade (esqueleto) |
| Economy | `Source/Plugins/Economy/` | SpaceSimCommon | Moedas, facções, mercado, missões (esqueleto) |
| Dialogue | `Source/Plugins/Dialogue/` | SpaceSimCommon | Diálogos, NPCs (esqueleto) |
| Characters | `Source/Plugins/Characters/` | SpaceSimCommon | Personagens, animações (esqueleto) |
| Ships | `Source/Plugins/Ships/` | SpaceSimCommon + Spaceflight | Modelos de nave, stats, blueprints concretos (esqueleto) |

### Interface de desacoplamento
`ISpaceflightPawn` em `Source/Plugins/Spaceflight/Source/Spaceflight/Public/ISpaceflightPawn.h`.
`ASpaceShip` (plugin Spaceflight) implementa a interface.
GameMode e HUD dependem da interface, não da classe concreta.

### Problema conhecido (não resolvido)
Não foi possível gerar ficheiros `.vcxproj` nem compilar via linha de comando porque a instalação do UE 5.7 não expõe `GenerateProjectFiles` diretamente pelo `RunUAT.bat`. **A compilação deve ser feita no Visual Studio (target `SpaceSimCoreEditor`) ou dentro do Unreal Editor.**

Erro ocorrido: plugin chamado "Core" conflitou com o módulo interno da UE. Renomeado para `SpaceSimCommon`. Verificar se o projeto abre sem o erro "This project requires the 'Core' plugin".

## O que falta fazer (Fase 1 — em andamento)

1. **Abrir o projeto no Unreal Editor** e verificar se compila sem erros.
2. **Colocar um `Space Scale Validator` no mapa `L_SpaceTest`** na origem `(0,0,0)`, com `Auto Spawn = true`.
3. **Executar PIE** e validar:
   - Marcadores `SpaceMarker_1km`, `10km`, `100km`, `1000km` aparecem.
   - HUD exibe distância até cada marcador e erro de precisão LWC.
   - Voo sem jitter visível até cada marcador.
   - `stat fps`, `stat unit`, `stat streaming` estáveis.
4. **Migrar `GameMode`/`HUD` completamente para interfaces** (remover dependência direta de `Ship/SpaceShip.h` se ainda houver).
5. **Criar blueprint de nave no plugin `Ships`** herde de `ASpaceShip` e apontar `FlightPawnClass` no GameMode.
6. **Origin rebasing / floating origin** para distâncias > 10 000 km (próxima fase).

## Ficheiros de documentação úteis
- `Docs/Modularity.md` — diretivas de modularidade e regras de dependência.
- `Docs/Plugins.md` — resumo de cada plugin.
- `Docs/Fase1.md` — passo a passo para criar a cena de teste no Editor.
- `AGENTS.md` — instruções da sessão, comandos essenciais, gotchas.

## Comandos essenciais
- Abrir projeto: duplo clique em `SpaceSimCore.uproject` ou Epic Games Launcher > Open Project.
- Compilar: Visual Studio, target `SpaceSimCoreEditor` (ou dentro do Editor).
- Criar mapa World Partition headless: `.\Tools\CreateWorldPartitionMap.ps1` (Editor fechado).
- Git LFS: `git lfs install --local` e `git lfs pull` após clone.

## Próximo passo imediato
Abrir o projeto no Unreal Editor, verificar compilação dos plugins e colocar o `Space Scale Validator` no mapa `L_SpaceTest` para iniciar os testes de validação LWC (1/10/100/1000 km).
