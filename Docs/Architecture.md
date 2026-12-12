# Arquitetura — Direção Técnica (UE5)

## Objetivo

Definir uma base modular, data-driven e extensível para suportar o vertical slice e a evolução para um jogo completo com DLCs.

## Stack base

- **Motor**: Unreal Engine 5 (projeto atual: UE 5.7).
- **Linguagem**: C++ para sistemas críticos; Blueprints para prototipagem, UI e composição de conteúdo.
- **Render**: DX12/SM6, Lumen, Virtual Shadows; Ray Tracing/Substrate avaliados conforme orçamento de performance.
- **Mundo grande**: Large World Coordinates, World Partition, streaming.

## Princípios

- **Separar simulação de apresentação**: regras do jogo não devem depender de widgets/efeitos visuais.
- **Data-driven**: naves, itens, facções, missões, biomas e economia definidos em dados.
- **Contratos claros**: interfaces para sistemas que vão evoluir (save, economia, spawning, streaming).
- **Performance por orçamento**: definir custos de CPU/GPU/memória por sistema.
- **Testar cedo o difícil**: escala, streaming e transição seamless antes de conteúdo em massa.

## Organização proposta (Source)

Estrutura inicial sugerida dentro de `Source/SpaceSimCore/`:

```text
Source/SpaceSimCore/
  Core/           # tipos base, subsistemas, utilitários, interfaces comuns
  Ship/           # nave, movimento 6DOF, componentes de nave
  World/          # planetas, streaming, gravidade, transição espaço/superfície
  Simulation/     # economia, facções, missões, IA sistémica
  Gameplay/       # loops: transporte, mineração, caça a recompensas
  UI/             # HUD, menus, interação
  Save/           # persistência, serialização, estado do mundo/jogador
  Data/           # Data Assets, tabelas, definições de schema
```

> Nota: no início pode ser um único módulo `SpaceSimCore`. Módulos UE separados podem ser introduzidos quando as fronteiras estiverem claras.

## Sistemas centrais

### 1. Coordenadas e escala
- Ativar/confirmar **Large World Coordinates**.
- Implementar estratégia de **origin rebasing / floating origin** para gameplay de grande distância.
- Separar coordenadas de simulação, mundo e apresentação quando necessário.
- Evitar assumir precisão `float` em distâncias espaciais.

### 2. Streaming e mundo seamless
- Usar **World Partition** e streaming de níveis/atores.
- Definir pipeline para planetas: terreno, LOD, biomas, objetos, cidades/bases.
- Transição espaço-superfície como máquina de estados com pré-carregamento/streaming contínuo.
- Orçamento de streaming: evitar spikes visíveis durante entrada atmosférica/pouso.

### 3. Nave e física
- Voo 6DOF em espaço; modo atmosfera/superfície com regras específicas.
- Gravidade direcional para corpos planetários.
- Separar modelo físico da nave (massas, empuxo, limites) em dados configuráveis.
- Considerar abstrações para superfícies/veículos futuros.

### 4. Gameplay e interação
- Sistema de interação genérico (interfaces) para bases, NPCs, recursos e objetos.
- Inventário/carga e itens como dados.
- Missões/objetivos orientados a dados e eventos.

### 5. Simulação: economia e facções
- Economia inicial simples: preços, oferta/demanda básica, recompensas.
- Facções/raças com estado de relação (aliado/neutro/inimigo) e reputação.
- Eventos de simulação desacoplados do tick visual quando possível.
- Preparar persistência de estado económico/facções.

### 6. Persistência
- Definir desde cedo o que é salvo: jogador, nave, inventário, mundo, facções, economia.
- Usar IDs estáveis para entidades e dados.
- Versionar saves para migração futura.
- Separar estado runtime de definição estática (Data Assets).

### 7. Data-driven / DLC-ready
- **Primary Data Assets / Data Tables** para conteúdo.
- Convenções de IDs e naming.
- Conteúdo organizado por packs/plugins quando fizer sentido para DLCs.
- Evitar hardcode de conteúdo de gameplay nas classes base.

## Convenções iniciais

- **Nomes**: claros e consistentes com padrões Unreal (`A`, `U`, `F`, `E`, `I`).
- **Pastas**: por domínio/sistema, não por tipo de ficheiro apenas.
- **C++**: sistemas críticos, lógica determinística/importante, performance.
- **Blueprints**: UI, protótipos, composição visual, tuning rápido.
- **Assets**: definir prefixos UE (`SM_`, `SK_`, `M_`, `MI_`, `T_`, `BP_`, `DA_`, etc.).
- **Commits**: pequenos, descritivos, por sistema/objetivo.

## Riscos e decisões em aberto

- **Planetas**: implementação própria vs. plugin/solução existente; avaliar custo, controle e performance.
- **Multiplayer**: decisão cedo; afeta replicação, autoridade, save e simulação.
- **Combate**: arcade vs. sim; afeta física, UI e balanceamento.
- **Escala do universo**: 1 sistema realista vs. escala comprimida para gameplay.
- **Pipeline de cidades**: procedural, manual, ou híbrido.

## Próximos passos técnicos

1. Criar estrutura de pastas em `Source/SpaceSimCore/`.
2. Definir tipos/interfaces base (interação, save, dados de nave, estado de missão).
3. Implementar protótipo de nave 6DOF.
4. Validar Large World Coordinates + origin rebasing (ver [`TechnicalChecklist.md`](TechnicalChecklist.md)).
5. Criar mapa de teste para transição espaço-superfície.
