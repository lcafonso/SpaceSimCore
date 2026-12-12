# Fase 1 — Protótipo de voo e escala espacial

Esta fase valida a navegação 6DOF, a escala espacial e a precisão de Large World Coordinates (LWC) antes de avançar para a transição espaço-superfície.

## Sistemas implementados nesta fase

### 1. Nave 6DOF (`Source/SpaceSimCore/Ship/SpaceShip.*`)
- **Pawn** com movimento translativo e rotacional completo.
- Componentes: `USceneComponent` (raiz), `UStaticMeshComponent` (mesh placeholder), `USpringArmComponent`, `UCameraComponent`.
- Input (legado, via `SetupPlayerInputComponent`):
  - `MoveForward` / `MoveBackward` — eixo X local (empuxo).
  - `StrafeRight` / `StrafeLeft` — eixo Y local.
  - `StrafeUp` / `StrafeDown` — eixo Z local.
  - `Turn` — rolagem em torno do eixo Y (yaw).
  - `LookUp` / `LookDown` — rotação em torno do eixo X (pitch).
  - `Roll` — rotação em torno do eixo Z (roll).
- Física simplificada: aceleração constante, inércia e arrasto (`Drag`) quando sem input.
- Variáveis expostas: `MaxSpeed`, `Acceleration`, `RotationSpeed`, `BoostMultiplier`, `Drag`.

### 2. GameMode base (`Source/SpaceSimCore/Core/SpaceSimCoreGameModeBase.*`)
- Define `DefaultPawnClass = ASpaceShip`.
- Define `HUDClass = ASpaceHUD`.

### 3. HUD de depuração (`Source/SpaceSimCore/UI/SpaceHUD.*`)
- Desenha na tela: velocidade, posição (X/Y/Z) e rotação (Pitch/Yaw/Roll).

## Configurações de input necessárias no Editor

Como este protótipo usa **input legado**, é necessário mapear os eixos nas **Project Settings > Input** (ou `Config/DefaultInput.ini`):

| Nome do eixo | Teclas sugeridas | Gamepad |
|---|---|---|
| `MoveForward` | W / S | Left Stick Y |
| `StrafeRight` | D / A | Left Stick X |
| `StrafeUp` | E / Q | — |
| `Turn` | Mouse X / Q-E (alternativo) | Right Stick X |
| `LookUp` | Mouse Y | Right Stick Y |
| `Roll` | — | Left/Right triggers |

> Nota: se não quiser configurar input manualmente, pode colar o conteúdo de `DefaultInput.ini` abaixo em `Config/DefaultInput.ini`.

### Exemplo `Config/DefaultInput.ini`

```ini
[/Script/Engine.InputSettings]
+AxisBindings=(AxisName="MoveForward",Key=W,Scale=1.0)
+AxisBindings=(AxisName="MoveForward",Key=S,Scale=-1.0)
+AxisBindings=(AxisName="StrafeRight",Key=D,Scale=1.0)
+AxisBindings=(AxisName="StrafeRight",Key=A,Scale=-1.0)
+AxisBindings=(AxisName="StrafeUp",Key=E,Scale=1.0)
+AxisBindings=(AxisName="StrafeUp",Key=Q,Scale=-1.0)
+AxisBindings=(AxisName="Turn",Key=MouseX,Scale=1.0)
+AxisBindings=(AxisName="LookUp",Key=MouseY,Scale=-1.0)
+AxisBindings=(AxisName="Roll",Key=Comma,Scale=-1.0)
+AxisBindings=(AxisName="Roll",Key=Period,Scale=1.0)
```

## Testes de validação (checklist)

- [ ] Nave responde a W/A/S/D/E/Q e mouse para rotação.
- [ ] Movimento tem inércia e não pára instantaneamente.
- [ ] Câmera segue a nave suavemente (Spring Arm).
- [ ] HUD exibe velocidade, posição e rotação em tempo real.
- [ ] Colocar marcadores de referência a 1 km, 10 km, 100 km e 1 000 km.
- [ ] Voar até cada marcador sem jitter visível de posição.
- [ ] `stat fps`, `stat unit` e `stat streaming` estáveis durante o voo.
- [ ] Save/load da posição da nave preserva precisão em longas distâncias.
- [ ] Confirmar `largeworldcoordinates="1"` no arranque do Editor.

## Próximos passos após esta fase

1. Validar origin rebasing / floating origin para distâncias > 10 000 km.
2. Criar corpo planetário simples e testar gravidade direcional.
3. Iniciar Fase 2 (transição espaço-superfície seamless).
