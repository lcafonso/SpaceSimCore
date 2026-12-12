# SpaceSimCore

Base técnica de um jogo de **simulação espacial seamless** em **Unreal Engine 5**, com foco em voo 6DOF, planetas jogáveis, transição espaço-superfície sem loading, economia interestelar e arquitetura expansível para futuras DLCs.

## Estado atual

- Projeto UE **5.7** em **C++** (`SpaceSimCore.uproject`)
- Módulo runtime: `SpaceSimCore`
- Configuração gráfica de alta qualidade: DX12/SM6, Lumen, Ray Tracing, Substrate, Virtual Shadows
- Documentação inicial e convenções em [`Docs/`](Docs/)
- Mapa de teste World Partition: `Content/Maps/L_SpaceTest`
- Repositório Git + Git LFS inicializados

## Requisitos

- **Unreal Engine 5.7**
- **Visual Studio 2022** com carga de trabalho *Game development with C++* e componentes recomendados para UE5
- **Git** e **Git LFS**

## Setup

1. Clone ou abra o repositório.
2. Garanta que o Git LFS está ativo:

   ```powershell
   git lfs install
   git lfs pull
   ```

3. Abra o projeto no Unreal Editor:

   - Faça duplo clique em `SpaceSimCore.uproject`, ou
   - No Epic Games Launcher / Unreal Editor, use **Open Project** e selecione `SpaceSimCore.uproject`.

   Se necessário, gere os ficheiros de projeto C++:

   ```powershell
   # Ajuste o caminho para a instalação do UE5
   & "C:\Program Files\Epic Games\UE_5.7\Engine\Build\BatchFiles\GenerateProjectFiles.bat" -project="D:\Unreal Projects\SpaceSimCore\SpaceSimCore.uproject" -game
   ```

4. Compile a target `SpaceSimCoreEditor` no Visual Studio e abra o editor.

## Documentação

- [`Docs/Vision.md`](Docs/Vision.md) — visão, pilares e escopo
- [`Docs/VerticalSlice.md`](Docs/VerticalSlice.md) — definição do primeiro marco jogável
- [`Docs/Architecture.md`](Docs/Architecture.md) — direção técnica e organização
- [`Docs/TechnicalChecklist.md`](Docs/TechnicalChecklist.md) — LWC, World Partition, streaming e testes
- [`Docs/Roadmap.md`](Docs/Roadmap.md) — fases de desenvolvimento

## Estrutura do repositório

```text
SpaceSimCore/
  Config/               # Configuração do projeto UE
  Content/              # Assets do jogo
  Docs/                 # Documentação de design e técnica
  Tools/                # Scripts de automação do projeto
  Source/
    SpaceSimCore/       # Módulo runtime principal
      Core/             # Tipos base, subsistemas, utilitários
      Ship/             # Nave, voo 6DOF, componentes
      World/            # Planetas, streaming, gravidade, transição
      Simulation/       # Economia, facções, missões, IA
      Gameplay/         # Loops: transporte, mineração, combate
      UI/               # HUD, menus, interação
      Save/             # Persistência e serialização
      Data/             # Data Assets, tabelas, definições
  SpaceSimCore.uproject
```

## Controlo de versão

- `.gitignore` cobre artefactos de build, cache e configurações locais.
- `.gitattributes` usa **Git LFS** para assets binários (`.uasset`, `.umap`, texturas, áudio, modelos, etc.).
- Recomendado: commits pequenos e descritivos, por sistema ou objetivo.

## Próximos passos

Consultar [`Docs/Roadmap.md`](Docs/Roadmap.md). O foco atual é a **Fase 0** (fundação) e, em seguida, o protótipo de **voo e escala espacial** da Fase 1.
