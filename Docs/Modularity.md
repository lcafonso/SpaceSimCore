# Modularidade — SpaceSimCore

## Objetivo
Cada domínio (voo, planetas, economia, diálogo, personagens, naves) é um **plugin UE independente**, reutilizável em outros projetos. O `SpaceSimCore.uproject` apenas os agrega.

## Estrutura
```
Source/Plugins/<Nome>/          <- plugin C++ (próprio .uplugin)
Content/Plugins/<Nome>/         <- conteúdo do plugin (blueprints, assets)
Docs/Plugins/<Nome>.md          <- documentação específica do plugin
```

## Dependências permitidas
```
SpaceSimCommon      <- sem dependência de plugin
Spaceflight         <- depende de SpaceSimCommon
Ships               <- depende de SpaceSimCommon + Spaceflight
CelestialBodies     <- depende de SpaceSimCommon
Economy             <- depende de SpaceSimCommon
Dialogue            <- depende de SpaceSimCommon
Characters          <- depende de SpaceSimCommon
```

## Regra de ouro
Nenhum header `Public` de um plugin inclui headers de outro plugin. Comunicação via `UInterface`, `UEngineSubsystem`/`UWorldSubsystem` e delegates.
