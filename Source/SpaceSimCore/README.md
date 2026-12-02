# Source / SpaceSimCore

Módulo runtime principal do projeto. As pastas abaixo definem as fronteiras iniciais dos sistemas; a lógica será adicionada de forma incremental durante o vertical slice.

| Pasta | Responsabilidade |
|---|---|
| `Core/` | Tipos base, subsistemas, utilitários e interfaces comuns. |
| `Ship/` | Nave, movimento 6DOF, controlo e componentes de voo. |
| `World/` | Planetas, gravidade, streaming, LOD e transição espaço-superfície. |
| `Simulation/` | Economia, facções, missões e IA sistémica. |
| `Gameplay/` | Loops de gameplay: transporte, mineração, caça a recompensas. |
| `UI/` | HUD, menus, interação e apresentação ao jogador. |
| `Save/` | Persistência, serialização e estado do jogador/mundo. |
| `Data/` | Data Assets, Data Tables e definições de conteúdo. |

## Regras iniciais

- Manter dependências entre pastas o mais unidirecionais possível.
- Evitar lógica de gameplay diretamente em atores de apresentação.
- Preferir dados configuráveis (Data Assets/Tables) a valores hardcoded.
- Introduzir módulos UE separados apenas quando as fronteiras estiverem estáveis.
