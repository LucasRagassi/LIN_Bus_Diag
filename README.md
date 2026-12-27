# LIN Bus Diag

Ferramenta em desenvolvimento para diagnóstico LIN de alternadores inteligentes.
A F1.8C implementa supervisão local com FreeRTOS no ESP8266EX da HW-364A V2.1.0.
A F1.8D validou o boot, mais de 30 minutos de operação e três resets em bancada. Ainda não há comunicação LIN ou driver OLED nativo.

## Compilar no Fedora 45 x86_64

Na raiz do repositório, use um caminho sem espaços e execute em Bash.

```bash
scripts/rtos setup
scripts/rtos check
scripts/rtos clean-build
scripts/rtos size
```

O setup reutiliza ferramentas presentes e prepara as ausentes em `.tools/`.
O build de referência usa GNU Make sequencial. Os binários ficam em
`.tools/current/build/`. Para repetir a compilação use `scripts/rtos build`.
No VS Code selecione **Terminal → Executar tarefa → RTOS**. Compilar não grava a placa.

- [Arquitetura e contratos](docs/ARCHITECTURE.md)
- [Plano de evolução](docs/ROADMAP.md)
- [Prova do SDK e origem das ferramentas](docs/F1.8B_VALIDACAO_AMBIENTE_RTOS.md)
- [Firmware mínimo, reprodução e validação futura](docs/F1.8C_FIRMWARE_MINIMO_RTOS.md)
- [Validação física da F1.8D](docs/F1.8D_VALIDACAO_FISICA_RTOS.md)

## Transição

`rtos/` contém o projeto nativo. `src/main.cpp` e `platformio.ini` permanecem
como referência Arduino independente. O scanner experimental foi apenas compilado, sem validação física.
O comando `pio run` na raiz seleciona Arduino. PlatformIO Native fica reservado
para futuros testes de módulos portáteis.
