# Hexacore Engine - Technical Overview

Este documento resume a arquitetura e as implementações técnicas realizadas no projeto para fins de estudo e referência.

## 1. Sistema de Build (CMake)
O projeto utiliza **CMake** para gerenciar a compilação multi-plataforma e dependências.
- **FetchContent:** Utilizamos este módulo para baixar e integrar o **GLFW** automaticamente do GitHub durante a configuração.
- **file(GLOB_RECURSE):** Comando usado para coletar todos os arquivos `.cpp` do diretório `src/` recursivamente, facilitando a adição de novos módulos sem editar o `CMakeLists.txt` constantemente.
- **Modern CMake:** O projeto utiliza alvos (`targets`) e propriedades (`target_link_libraries`, `target_include_directories`) em vez de variáveis globais, seguindo as melhores práticas atuais.

## 2. Sistema de Logger (C++20)
O `Logger` implementa macros globais para facilitar o rastreamento de informações no console.
- **Variadic Templates:** Permitem que as funções `Info` e `Error` aceitem qualquer número de argumentos de qualquer tipo.
- **Fold Expressions (C++17/20):** Utilizamos a sintaxe `(std::cout << ... << args)` para expandir o pacote de parâmetros e enviá-los sequencialmente para o stream de saída.
- **Macros (`#define`):** Usadas para encapsular as chamadas do Logger, permitindo que no futuro possamos injetar metadados como nome do arquivo e linha (`__FILE__`, `__LINE__`) automaticamente.

## 3. Abstração de Janela (Window System)
Implementamos um padrão de **Interface/Implementação** para manter o código do motor independente de plataforma.
- **Classe Abstrata `Window`:** Define o contrato (métodos virtuais puros `= 0`) que qualquer janela (Windows, Linux, Mac) deve seguir.
- **WindowsWindow (GLFW):** A implementação concreta que utiliza a biblioteca GLFW para criar o contexto da janela e gerenciar eventos de entrada.
- **Ponteiros Inteligentes (`std::unique_ptr`):** Garante a gestão automática de memória (RAII). A janela é destruída assim que o objeto `Application` sai de escopo.

## 4. Ciclo de Vida da Aplicação (Main Loop)
O coração da engine reside no `Application::Run()`.
- **Initialization:** O construtor de `Application` cria a janela.
- **Event Polling:** A cada frame, chamamos `OnUpdate()`, que por sua vez chama `glfwPollEvents()`. Isso é essencial para que o sistema operacional saiba que a aplicação não travou e para processar cliques e teclas.
- **Heartbeat:** O loop `while (m_Running)` continua executando até que o sinal de fechamento da janela seja detectado via `glfwWindowShouldClose`.

## 5. Gráficos (Vulkan)
O projeto já possui uma estrutura inicial para **Vulkan**.
- **VulkanContext:** Responsável por criar a `VkInstance`.
- **VulkanDevice:** Gerencia a seleção da placa de vídeo física (`VkPhysicalDevice`) e a criação do dispositivo lógico (`VkDevice`).
- **GLFW Integração:** A janela é criada com o parâmetro `GLFW_NO_API` para que o GLFW não crie um contexto OpenGL, permitindo que o Vulkan assuma o controle total do renderizador.

---
**Status Atual:** O motor inicializa, cria uma janela funcional e mantém um loop de execução estável com logs técnicos no console.
