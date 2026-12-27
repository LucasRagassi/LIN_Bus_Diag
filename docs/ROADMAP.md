# Roteiro

| Fase | Escopo e limite |
|---|---|
| F1.1–F1.7 | Hardware e console Arduino validados em 3935f5f |
| F1.8 | Scanner Arduino local compilado, sem confirmação física do OLED |
| F1.8A | Auditoria e escolha do SDK nativo |
| F1.8B | Prova isolada com hello_world |
| F1.8C | Firmware mínimo próprio e inspeção offline das imagens |
| F1.8D | Aprovada com F1.8C gravada, boot, ensaio de 30 minutos e três resets manuais validados |

Depois da bancada, reavaliar margens, estabilidade, testes nativos e identificação do OLED. A comunicação LIN dependerá de fases próprias para UART, Break, temporização, transceptor e validação elétrica. ESP32 com ESP-IDF é o candidato prioritário de evolução. Nenhum backend futuro foi criado.
