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

## Cena de teste no Editor (World Partition) — como criar os marcadores

O código já inclui as classes necessárias em `Source/SpaceSimCore/World/`:

- **`ASpaceTestMarker`** — ator marcador individual (ícone de billboard no Editor).
- **`ASpaceScaleValidator`** — ator que, colocado na origem `(0,0,0)`, spawn automaticamente os 4 marcadores a 1 km / 10 km / 100 km / 1 000 km ao longo do eixo X e valida a precisão LWC.
- **`ASpaceHUD`** (atualizado) — mostra a distância até cada marcador e o erro de precisão LWC da nave em tempo real.

### Passo a passo no Unreal Editor

1. **Compile o projeto** no Visual Studio (target `SpaceSimCoreEditor`) ou abra o projeto no Editor — ele deteta os novos ficheiros C++ e oferece compilar.
2. **Abra o mapa** `Content/Maps/L_SpaceTest` (World Partition, mapa padrão).
3. **Coloque um `Space Scale Validator` no nível:**
   - No painel **Place Actors**, procure por `SpaceScaleValidator` (ou arraste o Blueprint/classe C++ se existir).
   - Coloque o ator na origem do mundo `(0, 0, 0)`.
   - No Details, confirme que `Auto Spawn` está marcado (true).
   - Confirme `Marker Direction = X` (1, 0, 0) e as distâncias `1, 10, 100, 1000` km.
4. **Inicie o jogo (PIE):** o validador spawn os 4 marcadores (`SpaceMarker_1km`, `SpaceMarker_10km`, `SpaceMarker_100km`, `SpaceMarker_1000km`) e imprime no log o erro de precisão LWC da origem.
5. **Valide o voo:**
   - Voe com a nave até cada marcador (W/A/S/D/E/Q + mouse).
   - Confirme no HUD que a distância ao marcador vai a zero e que não há jitter visível de posição/câmera.
   - Ative `stat fps`, `stat unit`, `stat streaming` no console e confirme que se mantêm estáveis.
6. **Valide a precisão LWC:** o HUD mostra "Erro precisão LWC (nave)" em km. Perto da origem deve ser ~0; a 1 000 km pode aparecer um erro submilimétrico — isso é esperado e é exatamente o que LWC está a controlar.
7. **Guarde o mapa** (World Partition + One File Per Actor gerará ficheiros em `Content/__ExternalActors__/` — cobertos por Git LFS).

### Próximos passos após esta fase

1. Validar origin rebasing / floating origin para distâncias > 10 000 km.
2. Criar corpo planetário simples e testar gravidade direcional.
3. Iniciar Fase 2 (transição espaço-superfície seamless).
