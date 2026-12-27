// Written from the Debug code by contrib/translate.py; names without a source are placeholders.
// iblis: std:c++17

struct Object_143134DD0;
struct Object_143134DD0_1;
struct Object_143134DD0_2;
struct Object_143134DD0
{
    void* p00;                          // 0x00
};
struct Object_143134DD0_1
{
    char _unk0x00[0x80];
    void* p80;                          // 0x80
    void* p88;                          // 0x88
    char _unk0x90[0x30];
    void* pC0;                          // 0xC0
    char _unk0xC8[0x18];
    unsigned char nE0;                  // 0xE0
    char _unk0xE1[0x39F];
    unsigned char n488;                 // 0x480
    char _unk0x489[0x1D57];
    unsigned char n21E0;                // 0x21D8
};
struct Object_143134DD0_2
{
    char _unk0x00[0x10];
    void* p10;                          // 0x10
};
struct Interface_143134DD0
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32(void*, int, int, int, void*);
};

void* sub_000000014106B4B0(void*);   // 0x000000014106B4B0
void* sub_0000000142CC32B0(void*);   // 0x0000000142CC32B0
void* sub_0000000142CC8F90(void*);   // 0x0000000142CC8F90
int sub_00000001430940B0(void*);   // 0x00000001430940B0
int sub_000000014311A890(void*);   // 0x000000014311A890

// 0x0000000143134DD0
void sub_0000000143134DD0(Object_143134DD0_1* pArg1, Object_143134DD0_2* pArg2)
{
    void* pLocal1 = ((Object_143134DD0*)sub_0000000142CC8F90(pArg1->pC0))->p00;
    ((Interface_143134DD0*)pArg2->p10)->vf32(pArg1->p80, 0, 0, sub_00000001430940B0(&pLocal1), &pLocal1);
    void* aLocal2[] = { sub_0000000142CC32B0(sub_000000014106B4B0(&pArg1->n21E0)), ((Object_143134DD0*)sub_0000000142CC8F90(&pArg1->nE0))->p00, ((Object_143134DD0*)sub_0000000142CC8F90(&pArg1->n488))->p00 };
    ((Interface_143134DD0*)pArg2->p10)->vf32(pArg1->p88, 0, 0, sub_000000014311A890(aLocal2), aLocal2);
}
