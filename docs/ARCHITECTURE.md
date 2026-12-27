# Arquitetura da F1.8C

O SDK inicia o escalonador e chama `app_main`. O componente `rtos/main` é compilado em GNU99 pelo SDK. O código próprio usa C99. O Makefile define a versão uma vez e component.mk a transmite ao compilador.

| Arquivo | Responsabilidade |
|---|---|
| app.c | Inicialização, escalonamento, mensagem e console periódico |
| health_hal.h | Contrato em tipos de largura fixa, sem cabeçalhos do SDK |
| esp8266_health.c | Leitura das métricas e identificação inicial do alvo |

`health_read()` devolve por valor segundos monotônicos desde a inicialização e bytes de heap atual e mínimo. São leituras sucessivas em contexto de tarefa, sem reserva de memória nem garantia de instantâneo atômico. O mínimo do SDK soma mínimos por região com MALLOC_CAP_32BIT. Pode diferir do menor total simultâneo. `health_print_boot()` imprime uma vez a configuração e o código de reset do SDK. A Flash exibida é a configurada.

## Fluxo

| Tarefa | Prioridade relativa ao idle | Pilha | Decisão |
|---|---:|---:|---|
| health_task | +2 | 2.048 B | Leitura curta e envio sem aguardar console |
| logger_task | +1 | 3.072 B | Reserva adicional para printf e formatação |

São orçamentos iniciais sujeitos à medição física. O port define portSTACK_TYPE como uint8_t em freertos/port/esp8266/include/freertos/portmacro.h. O kernel aloca profundidade vezes sizeof(StackType_t) e mede a marca d’água em elementos da pilha. Ambos equivalem a bytes neste alvo. O código explicita a conversão. Conferir novamente ao mudar de port.

O produtor espera o primeiro período e usa vTaskDelayUntil com pdMS_TO_TICKS(1000), 100 ticks a 100 Hz. A fila FIFO guarda quatro cópias de 28 B (sete uint32_t, 112 B de carga útil). xQueueSend com espera zero descarta a mais recente se cheia. A próxima entrega bem-sucedida reflete as perdas acumuladas. Contadores sem sinal voltam a zero após 2³² incrementos. O logger bloqueia em xQueueReceive e é o único escritor periódico. A margem indica a menor folga histórica estimada por padrão de preenchimento, não o tamanho livre instantâneo. A primeira amostra pode anteceder o primeiro printf do logger.

## Falhas e memória

FreeRTOSConfig.h habilita alocação dinâmica e FreeRTOS.h fornece o padrão 0 para configSUPPORT_STATIC_ALLOCATION. A aplicação cria fila e tarefas apenas na inicialização, sem alocações explícitas por ciclo. Pilhas, objetos internos e custos da libc não aparecem integralmente na DRAM estática.

A fila precede o consumidor e o consumidor precede o produtor. Em falha, app_main imprime INIT FAILED com a etapa e retorna. Se o logger falhar, a fila é liberada. Se health falhar, o consumidor é encerrado antes da liberação da fila. O startup.c do SDK encerra a tarefa de entrada após o retorno. Não há repetição de inicialização, reinício solicitado ou desativação de watchdog.

## Evolução

A aplicação conhece FreeRTOS, mas as métricas da placa ficam atrás do contrato C. Isolar adaptações de port quando surgir diferença concreta. No futuro, manter LIN e diagnóstico independentes de SDK e do escalonamento, e separar comandos do OLED do I²C. Prever testes no Fedora com PlatformIO Native. Meta de reúso no ESP32 com ESP-IDF de pelo menos 80% das linhas próprias originais sem alteração, incluindo HAL no denominador e excluindo terceiros, gerados, comentários e linhas vazias. A meta ainda não foi medida.
