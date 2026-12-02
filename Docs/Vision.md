# SpaceSimCore — Visão do Projeto

## Resumo

**SpaceSimCore** é a base técnica e de design para um jogo de simulação espacial de alta fidelidade, inspirado em experiências como *Elite Dangerous*, *Wing Commander* e *Star Citizen*. O objetivo é construir um **core expansível** que permita evoluir para um jogo completo e futuras DLCs.

## Pilares

1. **Simulação espacial credível**
   - Voo de naves, navegação, combate, transporte, mineração e caça a recompensas.
   - Sistemas com regras consistentes e feedback claro ao jogador.

2. **Mundos seamless**
   - Viagem contínua entre espaço e superfície de planetas/luas, sem telas de loading.
   - Planetas com gravidade, ambientes, biomas, bases e cidades.

3. **Universo vivo e sistémico**
   - Economia interestelar dinâmica.
   - Facções/raças com relações aliadas, neutras e inimigas.
   - Missões e atividades que emergem do estado do mundo.

4. **Alta fidelidade visual e técnica**
   - Qualidade gráfica de topo dentro das capacidades do Unreal Engine 5.
   - Performance tratada como requisito desde o início.

5. **Arquitetura expansível**
   - Core modular e data-driven para suportar novos sistemas, conteúdos e DLCs.
   - Separação clara entre simulação, apresentação, dados e persistência.

## Experiência alvo

O jogador deve poder:
- Pilotar uma nave no espaço e em atmosfera.
- Viajar para planetas/luas e pousar em bases ou cidades.
- Participar em loops de gameplay como transporte, comércio, mineração e caça a recompensas.
- Interagir com uma economia e facções que reagem às suas ações.
- Explorar um sistema estelar com locais distintos e identidade própria.

## Escopo inicial (Vertical Slice)

Para validar o core, o primeiro marco será um **vertical slice** pequeno, jogável e tecnicamente representativo:

- 1 sistema estelar.
- 1 planeta e/ou 1 lua com transição seamless espaço↔superfície.
- 1 nave jogável com voo 6DOF.
- 1 local de pouso/base/cidade pequena.
- 1 loop de gameplay completo (transporte, mineração ou caça a recompensas).
- UI, save/load básico e dados configuráveis.

## Fora do escopo inicial

- Múltiplos sistemas estelares completos.
- Multiplayer em larga escala.
- Todas as raças, naves e loops de gameplay.
- Economia interestelar totalmente simulada.
- Conteúdo de DLC.

Esses elementos são objetivos de evolução, não requisitos do primeiro slice.

## Princípios de desenvolvimento

- **Começar pequeno, validar cedo**: provar o core antes de escalar conteúdo.
- **Data-driven**: conteúdo e regras em dados configuráveis sempre que possível.
- **Modularidade**: sistemas com fronteiras claras e dependências controladas.
- **Performance por design**: medir, perfilar e definir orçamentos.
- **Persistência desde cedo**: decisões de save/simulação afetam toda a arquitetura.
- **Realismo de produção**: escopo ambicioso exige iteração disciplinada.
