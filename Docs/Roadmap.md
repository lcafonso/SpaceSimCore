# Roadmap — SpaceSimCore

Roadmap técnico inicial para construir o core de uma simulação espacial seamless em Unreal Engine 5. O foco é validar riscos difíceis cedo e evoluir por camadas.

## Fase 0 — Fundação (atual)

**Objetivo**: preparar base do projeto, documentação e convenções.

- [x] Criar projeto UE5 C++ em branco.
- [x] Inspecionar estrutura inicial do projeto.
- [x] Criar `.gitignore` e `.gitattributes` (LFS).
- [x] Criar documentação base: `Vision.md`, `VerticalSlice.md`, `Architecture.md`, `Roadmap.md`.
- [x] Inicializar Git e configurar Git LFS.
- [ ] Definir convenções de código, assets e commits.
- [x] Criar estrutura inicial de pastas em `Source/SpaceSimCore/`.
- [x] Confirmar configurações de Large World Coordinates / World Partition no mapa de trabalho (ver [`TechnicalChecklist.md`](TechnicalChecklist.md)).
- [ ] Definir orçamento inicial de performance (FPS, resolução, hardware alvo).

**Saída**: projeto organizado, documentado e pronto para prototipagem.

## Fase 1 — Protótipo de voo e escala espacial

**Objetivo**: validar navegação 6DOF, escala espacial e precisão de Large World Coordinates (LWC).

- [x] Criar pawn/nave 6DOF básica (`Source/SpaceSimCore/Ship/SpaceShip.*`).
- [x] Input legado configurado (`Config/DefaultInput.ini`): thrust, strafe, yaw, pitch, roll.
- [x] HUD mínima: velocidade, orientação, posição (`Source/SpaceSimCore/UI/SpaceHUD.*`).
- [x] GameMode base com DefaultPawn e HUD definidos (`Source/SpaceSimCore/Core/SpaceSimCoreGameModeBase.*`).
- [ ] Cena de teste espacial com referência de escala (criar no Editor).
- [ ] Avaliar/implementar estratégia de origin rebasing.
- [ ] Testes de precisão em grandes distâncias (1 km, 10 km, 100 km, 1 000 km).

**Saída**: nave controlável com movimento estável em escala espacial e HUD de depuração.

## Fase 2 — Transição seamless espaço-superfície

**Objetivo**: provar viagem contínua sem loading.

- [ ] Criar corpo planetário de teste.
- [ ] Implementar gravidade direcional básica.
- [ ] Implementar transição atmosfera/superfície/espaço.
- [ ] Configurar streaming/World Partition para o cenário de teste.
- [ ] LOD básico de terreno e objetos.
- [ ] Perfil de performance na transição.

**Saída**: voo contínuo do espaço à superfície e regresso, sem loading visível.

## Fase 3 — Planeta jogável

**Objetivo**: tornar a superfície explorável e credível.

- [ ] Terreno planetário com biomas (mínimo 2).
- [ ] Regras de distribuição de biomas (altura, latitude, máscara, etc.).
- [ ] Props/vegetação/rochas com LOD e streaming.
- [ ] Base/cidade pequena com ponto de pouso.
- [ ] POI adicional para gameplay.
- [ ] Atmosfera/céu/iluminação básica coerente.

**Saída**: superfície jogável com identidade visual e pontos de interação.

## Fase 4 — Loop de gameplay MVP

**Objetivo**: entregar um ciclo jogável completo.

- [ ] Escolher loop inicial: transporte, mineração ou caça a recompensas.
- [ ] Inventário/carga e itens data-driven.
- [ ] Sistema de interação.
- [ ] Objetivos/missões simples.
- [ ] Economia mínima (recompensa/compra/venda).
- [ ] Save/load básico.
- [ ] UI mínima (HUD, inventário, objetivo, interação).

**Saída**: vertical slice completável do início ao fim.

## Fase 5 — Economia, facções e vida do mundo

**Objetivo**: adicionar profundidade sistémica.

- [ ] Modelo de facções/raças e relações.
- [ ] Reputação do jogador.
- [ ] Economia com oferta/demanda básica.
- [ ] Missões geradas por dados/regras simples.
- [ ] IA básica de naves/NPCs.
- [ ] Persistência do estado do mundo.

**Saída**: mundo com reações sistémicas básicas às ações do jogador.

## Fase 6 — Core expansível e preparação para DLC

**Objetivo**: escalar o core para produção e conteúdo futuro.

- [ ] Modularizar conteúdo (Data Assets, packs/plugins conforme necessário).
- [ ] Versionamento de dados e saves.
- [ ] Pipeline para adicionar planetas/sistemas/biomas/naves/itens.
- [ ] Ferramentas internas/debug (consoles, overlays, inspetores).
- [ ] Testes automatizados onde fizer sentido (simulação, dados, save).
- [ ] Otimização e hardening.

**Saída**: base técnica pronta para expansão de conteúdo e DLCs.

## Backlog pós-MVP (candidatos)

- Multiplayer / coop.
- Combate avançado.
- Mais loops: pirataria, exploração profunda, crafting, passengers.
- Geração procedural avançada de sistemas/planetas.
- Campanha/narrativa.
- Mod support / ferramentas de conteúdo.

## Riscos transversais

- **Escala e precisão**: tratar como requisito arquitetural, não correção tardia.
- **Streaming/performance**: perfilar em cada fase.
- **Scope creep**: manter vertical slice pequeno e backlog separado.
- **Complexidade de simulação**: começar simples, data-driven e iterar.
- **Multiplayer futuro**: decidir cedo se será requisito, pois afeta quase tudo.
