# Hexacore Engine - Documentação Técnica Detalhada

Este documento fornece uma análise exaustiva de cada arquivo do projeto, explicando sua função e as tecnologias de C++ envolvidas.

## 1. Mapa de Arquitetura (Mermaid)

```mermaid
graph TD
    subgraph "Camada de Aplicação"
        Main[main.cpp] --> App[Application.h/cpp]
    end

    subgraph "Camada de Núcleo (Core)"
        App --> Log[Logger.h/cpp]
    end

    subgraph "Camada de Abstração de Plataforma (Platform)"
        App --> WinInt[Window.h]
        WinInt --> WinImpl[Window.cpp / WindowsWindow]
        WinImpl --> GLFW[GLFW Library]
        App --> Input[Input.h/cpp]
    end

    subgraph "Camada de Renderização (Renderer)"
        App --> RendAPI[RendererAPI.h/cpp]
        RendAPI --> VulkCtx[VulkanContext.h/cpp]
        VulkCtx --> VulkDev[VulkanDevice.h/cpp]
        VulkDev --> VulkSwap[VulkanSwapchain.h/cpp]
        VulkSwap --> VULKAN_SDK[Vulkan SDK]
    end

    style Main fill:#f9f,stroke:#333,stroke-width:2px
    style App fill:#bbf,stroke:#333,stroke-width:2px
    style VULKAN_SDK fill:#f66,stroke:#333,stroke-width:4px
    style GLFW fill:#f66,stroke:#333,stroke-width:4px
```

---

## 2. Explicação Arquivo por Arquivo

### Raiz
- **CMakeLists.txt**: O roteiro de construção. Ele diz ao compilador quais arquivos ler, quais bibliotecas vincular (Vulkan, GLFW) e quais padrões de C++ usar (C++20).

### `src/`
- **main.cpp**: O ponto de entrada. Ele apenas inicializa o `Logger` e o objeto `Application`, chamando o método `Run()`. É mantido propositalmente simples.

### `src/core/`
- **Logger.h/cpp**:
    - **Técnico**: Usa `template<typename... Args>` (Variadic Templates) e `(std::cout << ... << args)` (Fold Expressions).
    - **Função**: Fornece um sistema de log centralizado. A separação em `HEXA_CORE_INFO` permite que você desative logs em versões de "Release" no futuro apenas mudando a macro.
- **Application.h/cpp**:
    - **Técnico**: Gerencia o ciclo de vida usando composição (`std::unique_ptr<Window>`).
    - **Função**: É a "classe mestra". Ela contém o loop principal (`while`) e coordena a atualização da janela e, futuramente, do renderizador.

### `src/platform/`
- **Window.h**:
    - **Técnico**: Interface puramente virtual. Define o "contrato" da janela.
    - **Função**: Permite que o resto da engine não saiba que estamos usando GLFW ou Windows. Ela só sabe que existe algo que pode ser "atualizado" (`OnUpdate`).
- **Window.cpp**:
    - **Técnico**: Contém a classe oculta `WindowsWindow`. Usa o padrão *Factory* (`Window::Create`) para instanciar a implementação correta.
    - **Função**: Implementa a lógica real do GLFW, cria a janela e verifica se ela deve fechar.
- **Input.h/cpp**:
    - **Função**: Interface para verificar estado de teclado e mouse. Atualmente é um esqueleto para futura implementação de eventos.

### `src/renderer/`
- **RendererAPI.h/cpp**:
    - **Função**: Abstração de alto nível da API gráfica. Permite trocar entre Vulkan, OpenGL ou DirectX no futuro.
  
### `src/renderer/vulkan/`
- **VulkanContext.h/cpp**:
    - **Função**: Inicializa a `VkInstance`. É o primeiro passo para qualquer aplicação Vulkan.
- **VulkanDevice.h/cpp**:
    - **Função**: Escolhe a GPU (física) e cria a interface de comando (lógica) com ela. Gerencia as "Queues" (filas de processamento).
- **VulkanSwapchain.h/cpp**:
    - **Função**: Gerencia os buffers de imagem que serão exibidos na tela. É o que permite que a imagem seja desenhada em um buffer enquanto o outro é mostrado (Double/Triple Buffering).

---

## 3. Conceitos de C++ Aplicados

1.  **RAII (Resource Acquisition Is Initialization)**: Usamos `std::unique_ptr` para que, quando a `Application` for destruída, a `Window` também seja, fechando o GLFW automaticamente sem vazamentos de memória.
2.  **Ponteiros Opacos / Abstração**: O `main.cpp` nunca vê o código do GLFW. Ele só vê a interface `Window`. Isso torna o código limpo e modular.
3.  **Namespaces**: Todo o código está dentro de `namespace Hexacore {}` para evitar conflitos de nomes com outras bibliotecas.
