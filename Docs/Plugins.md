# Plugins do SpaceSimCore — resumo

| Plugin | Pasta | Depende de | Responsabilidade |
|--------|-------|------------|------------------|
| SpaceSimCommon | `Source/Plugins/SpaceSimCommon/` | — | Tipos, tags, subsistemas partilhados |
| Spaceflight | `Source/Plugins/Spaceflight/` | SpaceSimCommon | Voo 6DOF genérico, física espacial, input legado |
| CelestialBodies | `Source/Plugins/CelestialBodies/` | SpaceSimCommon | Planetas, luas, gravidade, órbita |
| Economy | `Source/Plugins/Economy/` | SpaceSimCommon | Moedas, facções, mercado, missões |
| Dialogue | `Source/Plugins/Dialogue/` | SpaceSimCommon | Diálogos, NPCs, interação |
| Characters | `Source/Plugins/Characters/` | SpaceSimCommon | Personagens, animações, skeletons |
| Ships | `Source/Plugins/Ships/` | SpaceSimCommon + Spaceflight | Modelos de nave, stats, blueprints concretos |

## Regra de dependência (estrita)

```
SpaceSimCommon ──────┐
                     │
Spaceflight ─────────┼──► Ships
                     │
CelestialBodies ─────┘
Economy ─────────────┘
Dialogue ────────────┘
Characters ───────────┘
```

- Nenhum plugin inclui headers `Public` de outro plugin diretamente.
- Comunicação inter-plugin via `UInterface`, `UEngineSubsystem`/`UWorldSubsystem` e delegates declarados em `SpaceSimCommon`.
- Cada plugin é copiável para outro projeto UE e funciona sozinho (com `SpaceSimCommon`).

## LWC (Large World Coordinates)

- Posições mundiais: sempre `FVector` (double).
- Nunca `float` isolado para posição absoluta.
- Validador de precisão: `SpaceScaleValidator` em `Source/SpaceSimCore/World/`.
