#include "../lib/Emulador.h"
#include <stdio.h>

static unsigned int tests_run = 0;
static unsigned int tests_failed = 0;

#define CHECK(condition) do { \
    if(!(condition)){ \
        fprintf(stderr, "  falhou: %s (linha %d)\n", #condition, __LINE__); \
        return false; \
    } \
} while(0)

static bool check_test(const char *name, bool (*test)(void)){
    tests_run++;
    if(test()){
        printf("OK: %s\n", name);
        return true;
    }

    fprintf(stderr, "ERRO: %s\n", name);
    tests_failed++;
    return false;
}

static bool test_initialization(void){
    Emulador emu;
    initEmulator(&emu);

    CHECK(emu.sysCount == START_ADDR);
    CHECK(emu.regI == 0);
    CHECK(emu.DT == 0 && emu.ST == 0);
    CHECK(emu.running);
    CHECK(emu.posPilha == 0);
    CHECK(emu.regV[0] == 0 && emu.regV[15] == 0);
    CHECK(!emu.tela[0][0] && !emu.teclas[0]);
    return true;
}

static bool test_decode_and_fetch(void){
    Emulador emu;
    uint16_t opcode = 0;
    uint8_t nibble[4];
    initEmulator(&emu);

    emu.memoria[START_ADDR] = 0x6A;
    emu.memoria[START_ADDR + 1] = 0x12;
    CHECK(fetch(&emu, &opcode));
    CHECK(opcode == 0x6A12);
    CHECK(emu.sysCount == START_ADDR + 2);
    decode(opcode, nibble);
    CHECK(nibble[0] == 6 && nibble[1] == 10);
    CHECK(nibble[2] == 1 && nibble[3] == 2);

    emu.sysCount = MEMORY_S - 2;
    emu.memoria[MEMORY_S - 2] = 0x12;
    emu.memoria[MEMORY_S - 1] = 0x34;
    CHECK(fetch(&emu, &opcode));
    CHECK(opcode == 0x1234);
    CHECK(!fetch(&emu, &opcode));
    return true;
}

static bool test_timers(void){
    Emulador emu;
    initEmulator(&emu);
    emu.DT = 2;
    emu.ST = 1;

    decTimers(&emu);
    CHECK(emu.DT == 1 && emu.ST == 0);
    decTimers(&emu);
    CHECK(emu.DT == 0 && emu.ST == 0);
    return true;
}

static bool test_sound_timer_opcode(void){
    Emulador emu;
    uint8_t nibble[4];
    initEmulator(&emu);
    emu.regV[3] = 2;
    decode(0xF318, nibble);

    CHECK(execute(&emu, nibble) == OK);
    CHECK(emu.ST == 2);
    decTimers(&emu);
    CHECK(emu.ST == 1);
    decTimers(&emu);
    CHECK(emu.ST == 0);
    return true;
}

static bool test_add_with_carry(void){
    Emulador emu;
    uint8_t nibble[4];
    initEmulator(&emu);
    emu.regV[1] = 250;
    emu.regV[2] = 10;
    decode(0x8124, nibble);

    CHECK(execute(&emu, nibble) == OK);
    CHECK(emu.regV[1] == 4);
    CHECK(emu.regV[0xF] == 1);
    return true;
}

static bool test_stack_limits(void){
    Emulador emu;
    bool success = false;
    initEmulator(&emu);

    for(uint16_t i = 0; i < STACK_S; i++){
        CHECK(pilhaPush(&emu, (uint16_t)(START_ADDR + i)));
    }
    CHECK(!pilhaPush(&emu, 0x300));

    for(uint16_t i = STACK_S; i > 0; i--){
        CHECK(pilhaPop(&emu, &success) == START_ADDR + i - 1);
        CHECK(success);
    }
    (void)pilhaPop(&emu, &success);
    CHECK(!success);
    return true;
}

static bool test_draw_and_collision(void){
    Emulador emu;
    uint8_t nibble[4];
    initEmulator(&emu);
    emu.regI = 0x300;
    emu.regV[1] = WIDTH - 1;
    emu.memoria[emu.regI] = 0x80;
    decode(0xD121, nibble);

    CHECK(execute(&emu, nibble) == DRAW_EXECUTED);
    CHECK(emu.tela[0][WIDTH - 1]);
    CHECK(emu.regV[0xF] == 0);
    CHECK(execute(&emu, nibble) == DRAW_EXECUTED);
    CHECK(!emu.tela[0][WIDTH - 1]);
    CHECK(emu.regV[0xF] == 1);
    return true;
}

int main(void){
    check_test("inicialização do estado", test_initialization);
    check_test("decodificação e busca de opcode", test_decode_and_fetch);
    check_test("temporizadores saturam em zero", test_timers);
    check_test("FX18 carrega e ST decrementa", test_sound_timer_opcode);
    check_test("soma com carry", test_add_with_carry);
    check_test("limites da pilha", test_stack_limits);
    check_test("desenho e colisão de sprite", test_draw_and_collision);

    printf("\nTestes: %u executados, %u falharam.\n", tests_run, tests_failed);
    return tests_failed == 0 ? 0 : 1;
}
