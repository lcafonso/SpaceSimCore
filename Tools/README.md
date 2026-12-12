# Tools

Scripts auxiliares do projeto.

## Criar o mapa World Partition

`CreateWorldPartitionMap.ps1` cria `Content/Maps/L_SpaceTest` como mapa **World Partition** usando o `UnrealEditor-Cmd` e o Python Editor Script Plugin.

### Pré-requisitos

- Unreal Engine 5.7 instalado.
- Unreal Editor **fechado**.
- Projeto compilado pelo menos uma vez.

### Uso

```powershell
Set-Location "D:\Unreal Projects\SpaceSimCore"
.\Tools\CreateWorldPartitionMap.ps1
```

Se o engine estiver noutro caminho:

```powershell
.\Tools\CreateWorldPartitionMap.ps1 -EngineRoot "D:\Program Files\Epic Games\UE_5.7"
```

O script:

1. Arranca `UnrealEditor-Cmd` com o projeto.
2. Ativa o `PythonScriptPlugin` apenas para esta execução.
3. Executa `CreateWorldPartitionMap.py`.
4. Cria e guarda `/Game/Maps/L_SpaceTest` como mundo particionado.

### Verificação

Depois de correr:

```powershell
Get-ChildItem .\Content\Maps
```

Deves ver `L_SpaceTest.umap` e os ficheiros externos do World Partition.

Depois abre o projeto no Editor e confirma:

- `Window > World Partition` está disponível.
- `World Settings > World Partition` mostra o runtime grid.
- O mapa pode ser definido como `Default Game Map` e `Editor Startup Map`.

> Não executes este script com o Unreal Editor aberto. Ficheiros de mapa, config e módulos podem estar bloqueados.
