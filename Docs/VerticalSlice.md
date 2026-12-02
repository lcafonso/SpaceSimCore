# Vertical Slice — Definição

## Objetivo

Construir um protótipo jogável que valide os sistemas fundamentais do SpaceSimCore: voo, escala espacial, transição seamless espaço-superfície, interação básica e um loop de gameplay completo.

## Critério de sucesso

O jogador consegue, numa única sessão, iniciar no espaço ou numa base, pilotar a nave, viajar até um corpo planetário, entrar na atmosfera/superfície sem loading, completar um objetivo de gameplay, regressar e ter o progresso gravado.

## Escopo do slice

### Mundo
- **1 sistema estelar** jogável.
- **1 planeta** com gravidade, atmosfera básica e pelo menos 2 biomas distintos.
- **1 lua ou estação orbital** (opcional no primeiro passe, recomendada como segundo alvo).
- **1 base/cidade pequena** na superfície com ponto de pouso.
- **1 ponto de interesse** adicional (posto, mina, wreck, etc.).

### Nave e controlos
- 1 nave jogável.
- Voo 6DOF no espaço.
- Controlo adaptado em atmosfera/superfície (assistências básicas).
- HUD mínimo: velocidade, altitude/distância, estado da nave, objetivo.

### Transição seamless
- Viagem contínua espaço ↔ atmosfera ↔ superfície.
- Sem ecrãs de loading durante a transição.
- Streaming de terreno/objetos com LOD.
- Tratamento de escala/precisão (Large World Coordinates / origin rebasing).

### Loop de gameplay (escolher 1 para o MVP)

| Loop | Descrição | Sistemas necessários |
|---|---|---|
| **Transporte** | Apanhar carga numa localização e entregar noutra | Inventário/carga, marcadores, recompensa |
| **Mineração** | Extrair recurso num POI e vender/entregar | Interação, recurso, inventário, recompensa |
| **Caça a recompensas** | Localizar e neutralizar alvo simples | IA básica, combate, recompensa |

**Recomendação inicial**: começar com **Transporte** ou **Mineração** por exigir menos IA de combate; adicionar caça a recompensas depois.

### Sistemas mínimos
- Inventário/carga básico.
- Interação com pontos de interesse.
- Economia simples (recompensa/compra/venda mínima).
- Save/load básico do estado do jogador e mundo relevante.
- UI mínima (HUD, objetivo, interação, inventário).

## Fora do slice

- Múltiplas naves jogáveis.
- Combate profundo e balanceado.
- Economia interestelar complexa.
- Múltiplas raças com árvores de relações completas.
- Multiplayer.
- Geração procedural completa de galáxias.
- DLC pipeline completo (apenas preparar arquitetura).

## Riscos técnicos a validar cedo

| Risco | Impacto | Mitigação |
|---|---|---|
| Precisão/escala espacial | Movimento, física e posicionamento quebram a grandes distâncias | Large World Coordinates, origin rebasing, testes de distância cedo |
| Streaming seamless | Stutter/loading visível na transição | World Partition, LOD, profiling, orçamento de assets |
| Performance gráfica | FPS baixo em superfície/cidades | Orçamento de polígonos, Nanite/LOD, iluminação controlada, profiling |
| Complexidade de física/gravidade | Comportamento inconsistente entre espaço e superfície | Definir modelo físico simples primeiro, iterar |
| Scope creep | Projeto não atinge estado jogável | Manter slice pequeno, backlog separado para pós-MVP |

## Métricas iniciais

- Transição espaço-superfície sem loading visível.
- FPS estável no alvo definido para a máquina de desenvolvimento.
- Loop de gameplay completável do início ao fim.
- Save/load funcional para o estado crítico do slice.
- Nenhum erro crítico de posicionamento/escala no percurso principal.
