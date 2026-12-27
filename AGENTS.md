# LIN Bus Diag

## Fluxo de trabalho

- Confira `git status -sb` e `git log -1 --oneline`. Trabalhe somente em `develop`. Se outra branch estiver ativa, pare e informe o proprietário.
- Leia integralmente os arquivos do projeto antes de editá-los. Preserve alterações locais e limite as escritas ao repositório. Mantenha artefatos e caches locais em `.pio/` para Arduino e `.tools/` para RTOS.
- Não altere `main` nem execute operações destrutivas no Git. Gravação, commit e push exigem autorização explícita para cada ação.
- Respeite a fase solicitada. Não publique MAC, Chip ID ou outros identificadores em código, capturas ou relatórios. Remova os valores dos logs antes de compartilhá-los.

## Firmware e hardware

- Preserve a configuração validada de `hw364a_esp8266` em `platformio.ini` (PlatformIO Core 6.2.0, Espressif8266 4.2.1, Arduino ESP8266 3.1.2, nodemcuv2, 80 MHz). Não atualize dependências sem autorização.
- Na HW-364A V2.1.0 com ESP-12F, use números GPIO. Reserve GPIO6–11 para Flash e GPIO1/3 para serial a 115200 bps. Mantenha os diagnósticos de inicialização, uptime e heap livre.
- No scanner histórico F1.8, use somente Wire do framework para testar SDA/SCL em GPIO4/5 e GPIO5/4. Verifique ambas as linhas em HIGH antes de cada varredura. Não conecte nem implemente LIN.
- Registre um ACK como evidência de resposta no endereço testado. Exija validação independente para atribuí-lo ao OLED e confirmar controlador e resolução.

## Firmware nativo

- Desenvolva em `rtos/` com C99 e FreeRTOS do ESP8266 RTOS SDK v3.4. Aceite GNU99 quando exigido pelo SDK. Preserve o scanner em `src/main.cpp` como referência independente. Não introduza Arduino no RTOS.
- Isole SDK, registradores e placa na HAL incremental. Não use SDK em protocolo ou diagnóstico portátil. Use tipos de largura fixa, contratos com unidades e erros explícitos para operações falíveis. Separe OLED lógico do transporte. Evite camadas sem necessidade e plataformas fictícias.
- Planeje testes com PlatformIO Native no Fedora e reúso de pelo menos 80% do código próprio na migração para ESP32 com ESP-IDF. Mantenha particularidades do FreeRTOS fora dos algoritmos portáteis.
- Prefira recursos estáticos quando habilitados. Caso contrário, crie objetos na inicialização. Verifique retornos e preserve watchdogs. Não faça alocação explícita periódica.
- Na F1.8C não inicialize Wi-Fi, OLED, LIN ou OTA. Não altere SDK, partições ou ambiente global.

## Validação

- Para RTOS execute `scripts/rtos check`, `scripts/rtos clean-build` duas vezes e `scripts/rtos size`. Compare os SHA-256 dos três BIN, inspecione ELF, MAP, avisos e offsets. Para mudanças no histórico Arduino use `pio run` no ambiente isolado correspondente.
- Revise o diff e execute `git diff --check`. Informe ambiente, RAM, Flash, diferenças frente à referência, avisos, erros e limitações. Separe resultados de compilação de medições físicas.
- Pare após compilar. Somente com autorização específica para RTOS, confira porta, imagens e instruções em docs/F1.8C_FIRMWARE_MINIMO_RTOS.md. A tarefa de gravação é manual. Não misture os fluxos de upload.
- Ao validar o scanner histórico, confira níveis, ACKs e erros por combinação. Em todos os testes físicos acompanhe heap e uptime. Não avance de fase sem orientação.
