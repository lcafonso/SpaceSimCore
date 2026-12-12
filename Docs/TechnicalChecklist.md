# Checklist Técnico — UE5: Large World Coordinates e World Partition

## Objetivo

Confirmar que o projeto está preparado para mundos grandes e streaming, e definir os testes mínimos antes de avançar para o protótipo de voo e transição espaço-superfície.

Este documento cobre a **Fase 0** e os pré-requisitos técnicos da **Fase 1/2** do [`Roadmap.md`](Roadmap.md).

---

## 1. Estado atual do projeto

| Item | Estado |
|---|---|
| Motor | Unreal Engine **5.7** |
| Projeto | C++ (`SpaceSimCore.uproject`) |
| Mapa padrão | `/Game/Maps/L_SpaceTest` |
| Mapa de jogo do projeto | ✅ `Content/Maps/L_SpaceTest` |
| World Partition | ✅ Mapa particionado criado; confirmar runtime grid no Editor |
| Large World Coordinates | ✅ Ativo por omissão no UE5; validar convenções de código |
| Git + LFS | ✅ Inicializados |

> O mapa `L_SpaceTest` foi criado como mundo particionado e já está configurado como mapa de jogo/editor. A validação visual do runtime grid e dos testes de streaming continua pendente.

---

## 2. Large World Coordinates (LWC)

### 2.1. O que confirmar

- [x] O projeto usa **UE5.7**, onde o LWC é uma funcionalidade de engine e está ativo por omissão.
- [x] A opção antiga `Enable Large Worlds` do UE4 está **depreciada** em UE5 (`bEnableLargeWorlds_DEPRECATED`).
- [ ] O código novo usa `FVector` / `FVector::FReal` para posições de mundo, não `float` isolado.
- [ ] `FVector3f` é usado apenas para dados compactos/render, não como posição absoluta de mundo.
- [ ] Plugins e assets de terceiros não assumem coordenadas `float` para posições espaciais.

> Verificação feita no engine instalado (`UE_5.7`):
> - `FVector` é `UE::Math::TVector<double>` (`MathFwd.h`).
> - `FVector::FReal` é `double` (`Vector.h`).
> - `WorldSettings.h` expõe apenas `bEnableLargeWorlds_DEPRECATED`, confirmando que o toggle antigo já não é o mecanismo atual.
> - O arranque do `UnrealEditor-Cmd` registou `largeworldcoordinates="1"`.

### 2.2. Convenções de código

```cpp
// Posição de mundo: usar FVector (precisão do LWC)
FVector WorldPosition = Actor->GetActorLocation();

// Evitar posições de mundo em float
// float X = Actor->GetActorLocation().X; // evitar

// Dados compactos/render podem usar FVector3f, mas não para posição absoluta de mundo
FVector3f RenderPosition = FVector3f(RelativePosition);
```

Regras práticas:

- Preferir **coordenadas relativas ao jogador/câmera** para render, física local e efeitos.
- Evitar valores absolutos gigantes em materiais/shaders; usar posições relativas à câmara.
- Ter cuidado com `float` em:
  - replicação de rede;
  - save/load;
  - IA;
  - física;
  - sistemas de partículas;
  - cálculos de distância muito grandes.
- Para multiplayer futuro, não assumir que `FVector_NetQuantize` é suficiente em escalas astronómicas; planear replicação relativa/customizada.

### 2.3. Testes de precisão

Criar marcadores/atores de teste a várias distâncias e validar:

- [ ] 1 km
- [ ] 10 km
- [ ] 100 km
- [ ] 1 000 km
- [ ] 10 000 km

Em cada distância, verificar:

- [ ] Movimento sem jitter visível.
- [ ] Colisões e física estáveis.
- [ ] Câmara e sombras sem artefactos.
- [ ] Materiais/iluminação sem perda grave de precisão.
- [ ] Save/load mantém posições corretas.
- [ ] Navegação/IA não falha por distâncias grandes.

> Nota: LWC dá precisão, mas **não resolve sozinho** problemas de física, rendering ou rede em escalas espaciais. A estratégia de origem flutuante/rebasing continua a ser necessária.

---

## 3. World Partition

### 3.1. Criar o mapa de trabalho

No Unreal Editor:

1. `File > New Level`.
2. Escolher um template **Open World** / **Empty Open World** com World Partition.
3. Guardar como:

```text
Content/Maps/L_SpaceTest
```

4. Confirmar que o mapa está particionado:
   - Abrir `Window > World Partition`.
   - Verificar `World Settings > World Partition`.
   - Confirmar que existem runtime grids/células e que o streaming está ativo.

> Se o mapa não estiver particionado, usar a opção de conversão para World Partition disponível no editor.

#### Automação

O projeto inclui um script para criar o mapa via `UnrealEditor-Cmd`:

```powershell
.\Tools\CreateWorldPartitionMap.ps1
```

Requer o **Unreal Editor fechado**. Ver [`Tools/README.md`](../Tools/README.md).

O projeto já tem `bNewMapsEnableWorldPartition=True` em `Config/DefaultEngine.ini`, pelo que novos mapas criados no Editor também devem nascer com World Partition.

O mapa `L_SpaceTest` foi criado com sucesso pelo script. O log do `UnrealEditor-Cmd` confirmou `bIsOwningWorldPartitioned=1` e a inicialização do `WorldPartition`.

### 3.2. Definir como mapa do projeto

Em `Project Settings > Maps & Modes` (ou em `Config/DefaultEngine.ini`):

- [x] `Default Game Map` = `/Game/Maps/L_SpaceTest`
- [x] `Editor Startup Map` = `/Game/Maps/L_SpaceTest`
- [x] `Server Default Map` = `/Game/Maps/L_SpaceTest` (quando aplicável)

> O `Config/DefaultEngine.ini` já foi atualizado para estes valores.

> O valor atual `GameDefaultMap=/Engine/Maps/Templates/OpenWorld` deve ser substituído pelo mapa do projeto.

### 3.3. Configuração de streaming

Em `World Settings > World Partition`:

- [ ] Runtime Grid definido.
- [ ] Cell Size adequado ao tipo de mundo.
- [ ] Loading Range adequado à distância de visão.
- [ ] `Enable Streaming` ativo.
- [ ] HLOD Layer definido para objetos distantes.
- [ ] Estratégia de `Data Layers` avaliada (opcional no início).

Recomendação inicial:

- Começar com valores padrão e ajustar com testes.
- Para espaço, testar células maiores ou múltiplos grids.
- Não otimizar prematuramente; medir primeiro.

### 3.4. One File Per Actor (OFPA)

O World Partition usa **One File Per Actor**, o que gera muitos ficheiros `.uasset`.

- [ ] Confirmar que o Git/LFS lida bem com o volume de ficheiros.
- [ ] Fazer commits pequenos e frequentes.
- [ ] Evitar edições simultâneas no mesmo mapa por várias pessoas.

---

## 4. Origem flutuante / rebasing

### 4.1. O que validar

- [ ] Testar `UWorld::RequestNewWorldOrigin(FIntVector)` num mapa de teste.
- [ ] Verificar se o World Partition reage corretamente ao rebasing.
- [ ] Medir custo de rebasing (streaming, física, navegação, áudio, IA).
- [ ] Definir quando fazer rebasing: limiar de distância, momento seguro, histerese.
- [ ] Garantir que atores, componentes e sistemas corrigem as suas posições.

> **Atenção:** World Partition e origin rebasing não devem ser assumidos como compatíveis por defeito. Validar num protótipo pequeno antes de basear a arquitetura final nesta combinação.

### 4.2. Alternativas a avaliar

- Floating origin gerido pelo jogo (mover o mundo/atores em vez de mudar a origem do `UWorld`).
- Sistema de coordenadas hierárquico (sistema estelar → planeta → superfície local).
- Renderização relativa à câmara com origem local.
- Física local em coordenadas relativas ao jogador.

---

## 5. Transição espaço-superfície

### 5.1. Checklist de arquitetura

- [ ] Definir máquina de estados: `Space`, `Approach`, `Atmosphere`, `Surface`, `Landing`.
- [ ] Definir quando começa o streaming do planeta.
- [ ] Definir LODs de terreno, atmosfera, objetos e cidades.
- [ ] Definir transição de gravidade (zero-g → gravidade planetária).
- [ ] Definir transição de física/controlo da nave.
- [ ] Definir transição de áudio/ambiente.
- [ ] Garantir que não há loading screen.
- [ ] Testar entrada e saída repetidamente.

### 5.2. Métricas

- [ ] Sem stutter grave na transição.
- [ ] Sem pop-in inaceitável.
- [ ] Sem jitter de posição/câmara.
- [ ] FPS dentro do orçamento definido.
- [ ] Memória estável após várias transições.

---

## 6. Testes no editor

### 6.1. Teste base de World Partition

1. Abrir `L_SpaceTest`.
2. Colocar atores de referência a 1 km, 10 km, 100 km e 1 000 km.
3. Ativar `stat fps`, `stat unit` e `stat streaming`.
4. Voar/teleportar entre as referências.
5. Observar carregamento/descarregamento de células no painel World Partition.
6. Confirmar que não há falhas de streaming no percurso principal.

### 6.2. Teste de LWC

1. Colocar um ator pequeno numa posição muito distante.
2. Aproximar a câmara e verificar jitter/artefactos.
3. Alternar entre posições extremas.
4. Fazer save/load e confirmar posições.
5. Repetir com física ativa.

### 6.3. Teste de transição

1. Criar um corpo planetário simples.
2. Aproximar a nave a partir do espaço.
3. Entrar na atmosfera e pousar.
4. Descolar e regressar ao espaço.
5. Repetir 3–5 vezes e verificar memória/performance.

---

## 7. Critérios de aceitação da Fase 0

- [x] Existe um mapa do projeto com World Partition em `Content/Maps/`.
- [x] `Default Game Map` e `Editor Startup Map` apontam para o mapa do projeto.
- [ ] LWC confirmado e convenções de código definidas.
- [ ] Testes de precisão a várias distâncias executados.
- [ ] Estratégia de origin rebasing/floating origin decidida ou em protótipo.
- [ ] Streaming básico validado no mapa de teste.
- [ ] Resultados e decisões registados neste documento ou num ADR.

---

## 8. Riscos e decisões em aberto

| Tema | Risco | Próximo passo |
|---|---|---|
| World Partition + rebasing | Incompatibilidade ou custo elevado | Protótipo isolado |
| Escala de células | Streaming demasiado agressivo ou lento | Testar vários valores |
| Física em grande escala | Jitter/instabilidade | Física relativa ao jogador |
| Rede | Quantização insuficiente | Planear replicação relativa |
| HLOD de planetas | Qualidade/performance | Testar LOD próprio |
| OFPA | Muitos ficheiros no Git | Commits pequenos, LFS |

---

## 9. Registo de verificação

Preencher após cada teste:

| Data | Teste | Resultado | Notas |
|---|---|---|---|
| 2026-12-02 | Criação do mapa World Partition `L_SpaceTest` | ✅ | `Tools/CreateWorldPartitionMap.ps1`; exit 0; mapa e atores externos guardados |
| | | | |
| | | | |
