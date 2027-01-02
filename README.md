# CHIP-8 em C: [disassembler](https://github.com/otsuki1153/Disassembler-Model) e emulador

Projeto de estudo sobre emulação CHIP-8 clássico, escrito em C. O foco é o conjunto clássico de instruções, sem extensões Super-CHIP. O programa carrega uma ROM indicada na linha de comando, executa as instruções implementadas, desenha a tela em uma janela SDL3 e reproduz um beep enquanto o sound timer está ativo. O projeto de disassembler ligado no título é separado deste emulador.

## Estado do projeto

O núcleo implementa parte dos opcodes CHIP-8, a pilha, o desenho de sprites, uma janela SDL3 e entrada pelo teclado. Os timers DT e ST avançam em ticks de aproximadamente 60 Hz. O áudio gera um tom enquanto ST for maior que zero.

### Funcionalidades e próximos passos

| Área | Implementado | Falta fazer |
|---|---|---|
| Máquina | Memória de 4 KB, registradores V0–VF, I, contador de programa e tela 64 × 32. | Completar validações de limites e tratar falhas de leitura do contador de programa. |
| Pilha | Pilha de 16 posições; CALL e RET detectam overflow e underflow. | — |
| Instruções | Parte dos opcodes CHIP-8, incluindo teclado, temporizadores e memória. | Implementar os opcodes restantes e conferir compatibilidade. |
| ROM | Carrega uma ROM por argumento; aceita até 3.584 bytes. | Melhorar mensagens e tratamento de erros de arquivo. |
| Tela e teclado | Janela SDL3, eventos de fechamento e mapeamento das 16 teclas. | Corrigir a validação de EX9E/EXA1 e a liberação de FX0A. |
| Temporização e som | DT e ST decrementam separadamente, saturam em zero e usam um acumulador de tempo. O beep é enviado ao stream SDL3 enquanto ST for maior que zero. | Conferir o comportamento em mais ROMs e dispositivos de áudio. |
| Integração contínua | GitHub Actions compila para Windows x64 e Linux x64, executa os testes do núcleo e publica os executáveis. | Automatizar testes das ROMs. |

### Instruções implementadas

X e Y indicam registradores, NN é um valor de 8 bits, NNN é um endereço de 12 bits e N é um valor de 4 bits.

| Opcode(s) | Comportamento |
|---|---|
| 00E0, 00EE | Limpa a tela; retorna de uma sub-rotina. |
| 1NNN, 2NNN | Salta para NNN; chama uma sub-rotina em NNN. |
| 3XNN, 4XNN, 5XY0, 9XY0 | Pula a instrução seguinte conforme a comparação. |
| 6XNN, 7XNN | Carrega um imediato em VX; soma um imediato a VX. |
| 8XY0–8XY7, 8XYE | Cópia, operações lógicas, soma, subtração e deslocamentos. |
| ANNN, BNNN | Define I; salta para NNN + V0. |
| CXNN | Gera um valor aleatório e aplica a máscara NN. |
| DXYN | Desenha um sprite de N linhas e registra colisão em VF. |
| EX9E, EXA1 | Pula a instrução seguinte conforme o estado da tecla indicada por VX. |
| FX07 | Lê o delay timer DT em VX. |
| FX0A | Aguarda uma tecla pressionada e grava seu índice em VX; ainda não aguarda a liberação da tecla. |
| FX15, FX18 | Carrega VX em DT ou ST. |
| FX1E | Soma VX a I. |
| FX33, FX55, FX65 | Conversão BCD e transferência de registradores para ou da memória. |

Os deslocamentos 8XY6 e 8XYE copiam primeiro VY para VX. FX55 e FX65 também avançam I após transferir os registradores. O desenho corta sprites nas bordas da tela.

## Como funciona

1. `main.c` recebe um caminho de ROM, abre o arquivo e copia seus bytes para a memória a partir do endereço `0x200`.
2. `fetch` lê dois bytes em big-endian para formar um opcode e avança o contador de programa em dois.
3. `decode` divide o opcode em quatro nibbles. Por exemplo, `6A12` é separado em `6`, `A`, `1` e `2`.
4. `execute` aplica a instrução: pode atualizar registradores, pilha, memória, tela ou contador de programa.
5. A tela é atualizada na janela SDL3 ao longo da execução. Se o executor retornar uma instrução não implementada ou um erro de pilha/memória, o programa mostra a mensagem e encerra o ciclo.

## Arquivos do projeto

~~~text
.
├── .github/
│   └── workflows/
│       └── ci.yml             # Compilação automática no GitHub Actions
├── IBM_Logo.ch8               # ROM de exemplo
├── 1-chip8-logo.ch8           # Teste de display (Timendus)
├── 3-corax+.ch8               # Teste de opcodes (Timendus)
├── 4-flags.ch8                # Teste de flags (Timendus)
├── 5-quirks.ch8               # Teste de compatibilidade (Timendus)
├── 6-keypad.ch8               # Teste de teclado (Timendus)
├── 7-beep.ch8                 # Teste de som (Timendus)
├── tetris.ch8                 # ROM jogável de Tetris para CHIP-8 clássico
├── boas_praticas_emulacao.md  # Guia de práticas de desenvolvimento
├── lib/
│   ├── Emulador.h             # Estado e declarações do núcleo
│   ├── Emulador.c             # Execução dos opcodes e timers
│   ├── display.h              # Interface SDL3
│   └── display.c              # Janela, desenho e entrada do keypad
├── src/
    ├── main.c                 # Carregamento da ROM e ciclo principal
    ├── emulador               # Executável Linux incluído
    └── emulador.exe           # Executável Windows incluído
└── tests/
    └── test_emulador.c        # Testes automatizados do núcleo
~~~

A ROM 6-keypad.ch8 exercita a entrada. A ROM 7-beep.ch8 foi usada para conferir o beep e tocou normalmente. A ROM tetris.ch8 é jogável com Q/E para mover, W para girar e S para descer. A presença das ROMs de teste não significa que todas passem.

## Baixar executáveis

Os executáveis versionados também podem ser baixados diretamente:

- [Linux x64](https://github.com/henriqueMN1153/Chip8Emulator/raw/refs/heads/master/src/emulador)
- [Windows x64](https://github.com/henriqueMN1153/Chip8Emulator/raw/refs/heads/master/src/emulador.exe)

Para baixar os pacotes gerados pela CI, abra as [execuções do workflow](https://github.com/henriqueMN1153/Chip8Emulator/actions/workflows/ci.yml), escolha a execução mais recente concluída com sucesso e baixe `emulador-linux-x64` ou `emulador-windows-x64` em **Artifacts**. O pacote Windows inclui `emulador.exe` e `SDL3.dll`; o executável Windows versionado acima precisa dessa DLL na mesma pasta. No Linux, o binário precisa da biblioteca SDL3 de runtime (`libSDL3.so.0`) instalada.

## Executar

Passe o caminho da ROM como único argumento. Os comandos abaixo partem da pasta `src` do repositório; se baixar um artefato da CI, extraia o pacote e execute o binário na pasta extraída, passando o caminho da ROM como argumento.

### Linux

```sh
./emulador ../IBM_Logo.ch8
```

Se necessário, permita a execução com `chmod +x emulador`. Para executar uma ROM de teste, por exemplo:

```sh
./emulador ../3-corax+.ch8
```

### Windows (PowerShell)

```powershell
.\emulador.exe ..\IBM_Logo.ch8
```

Para executar uma ROM de teste:

```powershell
.\emulador.exe ..\3-corax+.ch8
```

### Compilar

Compile a partir da pasta `src`. O projeto usa SDL3 para abrir a janela gráfica, então inclua `display.c` e vincule a biblioteca SDL3.

Linux, com SDL3 e `pkg-config` instalados:

```sh
gcc -Wall -Wextra main.c ../lib/Emulador.c ../lib/display.c -o emulador $(pkg-config --cflags --libs sdl3)
```

Windows no CMD, com GCC e SDL3 do MSYS2 UCRT64:

```cmd
gcc -Wall -Wextra main.c ..\lib\Emulador.c ..\lib\display.c -IC:\msys64\ucrt64\include -LC:\msys64\ucrt64\lib -lSDL3 -o emulador.exe
```

Ajuste os caminhos de include e biblioteca se o MSYS2 estiver instalado em outro local. Execute o comando dentro de `src`.

## Disassembler

O [disassembler CHIP-8](https://github.com/otsuki1153/Disassembler-Model) é um projeto separado que lê uma ROM e traduz os opcodes em mnemônicos. A análise linear não diferencia código de dados, então bytes de sprites podem aparecer como instruções desconhecidas.

## Referências

- [Como escrever um interpretador CHIP-8 — Tobias V. Langhoff](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)
- [Tabela de opcodes CHIP-8 — Gulrak](https://chip8.gulrak.net)
- [Suíte de testes CHIP-8 — Timendus](https://github.com/Timendus/chip8-test-suite)
- [Referência técnica CHIP-8 de Cowgod](https://github.com/trapexit/chip-8_documentation/blob/master/Misc/Cowgod's%20CHIP-8%20Technical%20Reference.pdf)

## Licença

A definir.

## Configuração de execução

O main.c atualmente define emu.legacy_mode como true. O antigo prompt de seleção está comentado, então o programa inicia sempre no modo legado: executa até 50 instruções por ciclo e encerra o lote após DXYN. Para voltar à seleção interativa ou permitir o modo recente, essa configuração precisa ser reintroduzida no código.

## Desenho de sprites

A instrução `DXYN` limita as coordenadas iniciais aos limites da tela usando o resto da divisão por sua largura e altura (`64 × 32`). O sprite é desenhado pixel a pixel e as partes que ultrapassam as bordas direita ou inferior são cortadas; elas não reaparecem do outro lado. `VF` é zerado antes do desenho e passa a `1` quando um pixel já aceso é apagado, indicando colisão. A execução informa ao ciclo principal que um desenho foi realizado, o que encerra o ciclo da configuração antiga.

## Limitações atuais

A seleção de modo não é feita pelo terminal; o modo legado está fixo no código. FX0A não aguarda a liberação da tecla e a validação de índice de EX9E e EXA1 precisa ser corrigida. O emulador não implementa extensões Super-CHIP, como os opcodes de scrolling. A CI compila o programa e roda os testes do núcleo, mas não abre a janela nem executa as ROMs.

## Referência técnica do núcleo

### Estado da máquina

A estrutura `Emulador`, declarada em `lib/Emulador.h`, reúne o estado completo mantido pelo núcleo:

| Campo | Tipo e dimensão | Uso |
|---|---|---|
| `memoria` | 4.096 bytes (`uint8_t`) | Memória endereçável de `0x000` a `0xFFF`. |
| `regV` | 16 bytes (`uint8_t`) | Registradores gerais `V0` a `VF`, com valores de 0 a 255. |
| `regI` | 16 bits (`uint16_t`) | Registrador de índice usado em endereços e operações com memória. |
| `sysCount` | 16 bits (`uint16_t`) | Contador de programa; inicia em `0x200`. |
| `pilha` | 16 endereços (`uint16_t`) | Endereços de retorno das sub-rotinas. |
| `posPilha` | 8 bits (`uint8_t`) | Próxima posição disponível na pilha. |
| `tela` | 32 × 64 valores booleanos | Buffer monocromático de pixels. |
| `teclas` | 16 valores booleanos | Estado das teclas CHIP-8 atualizado pelos eventos da janela SDL3. |
| `DT`, `ST` | 8 bits cada | Registradores de delay e sound timer. |
| `legacy_mode` | booleano | Seleciona os detalhes de compatibilidade da configuração antiga. |

`initEmulator` inicializa o contador de programa em `START_ADDR` (`0x200`), zera `I`, pilha, registradores, memória, tela e teclas, e começa com o modo antigo desativado; main.c depois fixa emu.legacy_mode como true. O carregador aceita ROMs de até 3.584 bytes, que cabem no intervalo de `0x200` até o fim da memória (`0xFFF`). A rotina também escreve o valor `1` no endereço `0x1FF`; o núcleo atual não declara uma tabela de fontes nessa região.

### Busca e decodificação

Cada opcode CHIP-8 ocupa dois bytes. `fetch` combina o byte de maior endereço primeiro como byte alto (big-endian), retorna o opcode de 16 bits e avança `sysCount` em dois. `decode` divide esse valor em quatro nibbles de 4 bits, usados por `execute` para selecionar a operação e os registradores.

As rotinas de salto e de condição alteram o fluxo diretamente: `1NNN` e `BNNN` substituem o contador de programa; os saltos condicionais avançam mais dois bytes quando a condição é satisfeita. `2NNN` guarda o endereço da instrução seguinte na pilha antes de saltar. `00EE` recupera o endereço do topo. A pilha tem capacidade para 16 chamadas aninhadas.

### Lista detalhada de opcodes executados

`VX` e `VY` são registradores selecionados pelos dígitos `X` e `Y`; `NN` é um imediato de 8 bits; `NNN` é um endereço de 12 bits; `N` é a altura do sprite em linhas.

| Opcode | Operação implementada | Efeito principal |
|---|---|---|
| `00E0` | `CLS` | Limpa todos os pixels do buffer. |
| `00EE` | `RET` | Retira um endereço da pilha e o define como contador de programa. |
| `1NNN` | `JP NNN` | Salta para o endereço `NNN`. |
| `2NNN` | `CALL NNN` | Empilha o contador de programa atual e chama `NNN`. |
| `3XNN` | `SE VX, NN` | Pula uma instrução se `VX == NN`. |
| `4XNN` | `SNE VX, NN` | Pula uma instrução se `VX != NN`. |
| `5XY0` | `SE VX, VY` | Pula uma instrução se `VX == VY`; outros finais de `5XY*` não são implementados. |
| `6XNN` | `LD VX, NN` | Carrega o imediato em `VX`. |
| `7XNN` | `ADD VX, NN` | Soma o imediato a `VX`; o resultado é armazenado em 8 bits. |
| `8XY0` | `LD VX, VY` | Copia `VY` para `VX`. |
| `8XY1` | `OR VX, VY` | Armazena `VX OR VY` em `VX`. |
| `8XY2` | `AND VX, VY` | Armazena `VX AND VY` em `VX`. |
| `8XY3` | `XOR VX, VY` | Armazena `VX XOR VY` em `VX`. |
| `8XY4` | `ADD VX, VY` | Soma os valores; `VF` recebe 1 se houver carry, caso contrário 0. |
| `8XY5` | `SUB VX, VY` | Calcula `VX - VY`; `VF` recebe 1 se `VX >= VY`. |
| `8XY6` | `SHR VX, VY` | Copia `VY` para `VX`, desloca à direita e guarda o bit menos significativo em `VF`. |
| `8XY7` | `SUBN VX, VY` | Calcula `VY - VX`; `VF` recebe 1 se `VY >= VX`. |
| `8XYE` | `SHL VX, VY` | Copia `VY` para `VX`, desloca à esquerda e guarda o bit mais significativo original em `VF`. |
| `9XY0` | `SNE VX, VY` | Pula uma instrução se `VX != VY`; outros finais de `9XY*` não são implementados. |
| `ANNN` | `LD I, NNN` | Carrega o endereço em `I`. |
| `BNNN` | `JP V0, NNN` | Salta para `NNN + V0`. |
| `CXNN` | `RND VX, NN` | Gera um byte pseudoaleatório e aplica AND com `NN`. |
| `DXYN` | `DRW VX, VY, N` | Lê `N` bytes a partir de `I`, desenha sprites de 8 pixels de largura e atualiza a flag de colisão `VF`. |
| `EX9E` | `SKP VX` | Pula uma instrução se a tecla de índice `VX` estiver marcada como pressionada. |
| `EXA1` | `SKNP VX` | Pula uma instrução se a tecla de índice `VX` não estiver marcada como pressionada. |
| `FX07` | `LD VX, DT` | Copia o delay timer para `VX`. |
| FX0A | LD VX, K | Aguarda uma tecla pressionada e grava seu índice em VX; ainda não aguarda a liberação. |
| `FX15` | `LD DT, VX` | Copia `VX` para o delay timer. |
| `FX18` | `LD ST, VX` | Copia `VX` para o sound timer; enquanto ST estiver ativo, o SDL reproduz um tom. |
| `FX1E` | `ADD I, VX` | Soma `VX` a `I`. |
| `FX33` | `LD B, VX` | Escreve centenas, dezenas e unidades decimais de `VX` em `I`, `I+1` e `I+2`. |
| `FX55` | `LD [I], VX` | Salva `V0` até `VX` na memória a partir de `I`. |
| `FX65` | `LD VX, [I]` | Carrega em `V0` até `VX` os bytes a partir de `I`. |

As operações `FX55` e `FX65` avançam `I` em `X + 1` depois da transferência. Os deslocamentos sempre copiam primeiro `VY` para `VX`, inclusive quando `X` e `Y` são iguais. Nas operações de soma e subtração que definem `VF`, o código escreve primeiro o resultado em `VX` e depois a flag em `VF`; portanto, quando `X == F`, a atualização final de `VF` prevalece.

### Instruções reconhecidas apenas pelo disassembler

disassemble formata mnemônicos para exibição, mas isso não significa que execute implemente a instrução. SYS NNN e FX29 ainda não estão implementados. Opcodes fora dos padrões listados acima também retornam NOT_IMPLEMENTED e encerram o ciclo.

### Memória e erros de limite

As operações de sprite verificam se cada byte lido por `DXYN` cabe na memória. `FX33` verifica se os três bytes de saída cabem; `FX55` e `FX65` verificam cada byte da transferência. As falhas retornam `MEMORY_OUT_OF_BOUNDS`. Chamadas além das 16 posições da pilha retornam `STACK_OVERFLOW`; `RET` sem chamada anterior retorna `STACK_UNDERFLOW`. Índices de tecla fora do intervalo retornam `KEYBOARD_OUT_OF_BOUNDS`.

A busca verifica se há pelo menos dois bytes disponíveis antes de ler um opcode. Atualmente, quando essa verificação falha, `runEmulator` imprime uma mensagem, mas não transforma a falha em um status de erro; por isso o comportamento ao chegar ao fim da memória ainda precisa de tratamento. O laço também detecta uma instrução cujo contador de programa permanece igual ao valor anterior como tentativa de salto para si mesma e encerra a execução.

### Temporizadores, teclado e saída

O loop mede o tempo com o contador de alta resolução da SDL e acumula os intervalos. A cada aproximadamente 1/60 de segundo, decTimers decrementa DT e ST separadamente; ambos permanecem em zero quando terminam. FX07 lê DT, FX15 carrega DT e FX18 carrega ST.

O keypad recebe KEY_DOWN e KEY_UP da janela SDL3. O mapeamento físico é 1 2 3 4 / Q W E R / A S D F / Z X C V para as teclas CHIP-8 1 2 3 C / 4 5 6 D / 7 8 9 E / A 0 B F. Ao perder o foco, o emulador limpa o estado das teclas.

EX9E e EXA1 consultam o vetor de teclas usando o valor armazenado em VX. A validação de limite ainda precisa verificar esse valor, pois o código atual confere o número do registrador. FX0A mantém o opcode pendente até detectar uma tecla pressionada, grava seu índice em VX e continua; ainda não espera que a tecla seja solta.

O programa abre um SDL_AudioStream mono em ponto flutuante a 44.100 Hz. `buildSound` gera blocos de amostras de uma onda quadrada de 440 Hz, mantendo a fase entre blocos. Enquanto ST for maior que zero, `main.c` envia os blocos ao stream; quando ST chega a zero, limpa a fila de áudio. Se o stream não abrir, o emulador continua sem som.

### Detalhes do carregamento da ROM

O executável exige exatamente um argumento além do nome do programa: o caminho da ROM. Ele abre o arquivo em modo binário, mede seu tamanho, rejeita arquivos maiores que 3.584 bytes e copia os bytes para memoria[0x200]. Não há prompt de modo durante a inicialização. Erros de abertura ou leitura encerram a inicialização com uma mensagem no terminal.

### Construção e dependências

O projeto depende da SDL3. Os comandos partem da pasta src e compilam main.c, ../lib/Emulador.c e ../lib/display.c.

Linux, com SDL3 e pkg-config instalados:

~~~sh
gcc -Wall -Wextra main.c ../lib/Emulador.c ../lib/display.c -o emulador $(pkg-config --cflags --libs sdl3)
~~~

Windows, no PowerShell com GCC e SDL3 do MSYS2 UCRT64:

~~~powershell
& 'C:\msys64\ucrt64\bin\gcc.exe' -Wall -Wextra main.c ..\lib\Emulador.c ..\lib\display.c '-IC:\msys64\ucrt64\include' '-LC:\msys64\ucrt64\lib' -lSDL3 -o emulador.exe
~~~

Ajuste os caminhos se o MSYS2 estiver instalado em outro local.

### Integração contínua

O workflow .github/workflows/ci.yml roda em pushes e pull requests. Em Windows x64 (MSYS2 UCRT64) e Linux x64 (Ubuntu), ele instala as dependências, compila o emulador, compila e executa `tests/test_emulador.c` e publica artefatos independentes: `emulador-windows-x64` (`emulador.exe` e `SDL3.dll`) e `emulador-linux-x64` (`emulador`). A CI não abre a janela SDL nem executa as ROMs.

### Escopo dos arquivos de teste

As ROMs `1-chip8-logo.ch8`, `3-corax+.ch8`, `4-flags.ch8`, `5-quirks.ch8`, `6-keypad.ch8` e `7-beep.ch8` cobrem áreas diferentes. A ROM `tetris.ch8` é um jogo, não um teste da CI. Os testes automatizados do núcleo cobrem inicialização, busca e decodificação, temporizadores, FX18, soma com carry, limites da pilha e desenho com colisão. Eles não substituem a execução manual das ROMs; teclado e alguns opcodes ainda têm limitações descritas acima.
