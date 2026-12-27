// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.

struct Object_1412CFB90;
struct Object_143132A40;
struct Object_143132A40_1;
struct Object_143132A40_2;
struct Object_143132A40_3;
struct Object_143132A40_4;
struct Object_143132A40_5;
struct Object_143132A40_5
{
    char _unk0x00[0x10];
};
struct Object_143132A40_4
{
    void* _unk0x00[2];
};
struct Object_143132A40_3
{
    char _unk0x00[0x348];
    unsigned char n348;                     // 0x348
};
struct Object_143132A40_2
{
    void* _unk0x00[2];
};
struct Object_143132A40_1
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
    char _unk0x09[0xF];
    unsigned char n18;                      // 0x18
    char _unk0x19[0xF];
    Object_143132A40_5 at28[1];             // 0x28
    char _unk0x38[0x20];
    unsigned char n58;                      // 0x58
    char _unk0x59[0x7];
    unsigned char n60;                      // 0x60
    char _unk0x61[0x7];
    void* ap68[1];                          // 0x68
    char _unk0x70[0x10];
    void* p80;                              // 0x80
    void* p88;                              // 0x88
    void* ap90[1];                          // 0x90
    char _unk0x98[0x2140];
    unsigned char n21E0;                    // 0x21D8
};
struct Object_143132A40
{
    void* _unk0x00[2];
};
struct Object_1412CFB90
{
    void* operator=(void*);   // 0x00000001412CFB90
};

void sub_00000001410668D0(void*);   // 0x00000001410668D0
void* sub_000000014106B4B0(void*);   // 0x000000014106B4B0
void* sub_0000000142B6DCD0(void*, void*);   // 0x0000000142B6DCD0
void sub_0000000142B6E870(void*);   // 0x0000000142B6E870
void sub_0000000142B6E9B0(void*);   // 0x0000000142B6E9B0
// iblis: differs a destructor, called for a part of the object
void* sub_0000000142B6ECA0(void*, void*);   // 0x0000000142B6ECA0
void* sub_0000000142C86F30(void*, void*);   // 0x0000000142C86F30
void* sub_0000000142C86FC0(void*, void*);   // 0x0000000142C86FC0
void* sub_0000000142CA1670(void*, void*);   // 0x0000000142CA1670
void sub_0000000142D75860(void*);   // 0x0000000142D75860
// iblis: differs this caller does not show the class behind the pointer
void sub_0000000142EC03D0(void*, void*);   // 0x0000000142EC03D0
void sub_0000000143134570(void*, void*);   // 0x0000000143134570
void sub_0000000143134CE0(void*, void*);   // 0x0000000143134CE0

// 0x0000000143132A40
void sub_0000000143132A40(Object_143132A40_1* pArg1, Object_143132A40_3* pArg2)
{
    Object_143132A40 tLocal1;
    sub_0000000142B6DCD0(&tLocal1, nullptr);
    sub_0000000142B6ECA0(&pArg1->n08, &tLocal1);
    sub_0000000142B6E9B0(&tLocal1);
    Object_143132A40_2 tLocal2;
    sub_0000000142B6DCD0(&tLocal2, nullptr);
    sub_0000000142B6ECA0(&pArg1->n18, &tLocal2);
    sub_0000000142B6E9B0(&tLocal2);
    void* pLocal3 = &pArg2->n348;
    sub_0000000142EC03D0(pLocal3, pArg1->p80);
    void* pLocal4 = &pArg2->n348;
    sub_0000000142EC03D0(pLocal4, pArg1->p88);
    for (unsigned int nLocal5 = 0; nLocal5 < 4; ++nLocal5)
    {
        void* pLocal6 = &pArg2->n348;
        sub_0000000142EC03D0(pLocal6, pArg1->ap90[(int)nLocal5]);
    }
    void* pLocal7;
    sub_0000000142C86F30(&pLocal7, nullptr);
    sub_0000000142CA1670(&pArg1->n58, &pLocal7);
    sub_0000000142B6E870(&pLocal7);
    void* pLocal8;
    sub_0000000142C86F30(&pLocal8, nullptr);
    sub_0000000142CA1670(&pArg1->n60, &pLocal8);
    sub_0000000142B6E870(&pLocal8);
    for (unsigned int nLocal9 = 0; nLocal9 < 3; ++nLocal9)
    {
        Object_143132A40_4 tLocal10;
        sub_0000000142B6DCD0(&tLocal10, nullptr);
        sub_0000000142B6ECA0(&pArg1->at28[(int)nLocal9], &tLocal10);
        sub_0000000142B6E9B0(&tLocal10);
        void* pLocal11;
        sub_0000000142C86F30(&pLocal11, nullptr);
        sub_0000000142CA1670(&pArg1->ap68[(int)nLocal9], &pLocal11);
        sub_0000000142B6E870(&pLocal11);
    }
    sub_0000000143134570(pArg1, pArg2);
    sub_0000000143134CE0(pArg1, pArg2);
    sub_0000000142D75860(sub_000000014106B4B0(&pArg1->n21E0));
    void* pLocal12;
    sub_0000000142C86FC0(&pLocal12, nullptr);
    ((Object_1412CFB90*)(&pArg1->n21E0))->operator=(&pLocal12);
    sub_00000001410668D0(&pLocal12);
}
