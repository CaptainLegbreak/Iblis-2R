// Written from the Debug code by contrib/translate.py; names without a source are placeholders.

struct D2SeedStrc;
struct Object_140A3EBC0;
struct Object_140DA27D0;
struct Object_140D9B510;
struct Object_140D9B510_1;
struct Object_140D9B510_2;
struct Object_140D9B510_3;
struct Object_140D9B510_4;
struct Object_140D9B510
{
    void* p00;                          // 0x00
    unsigned char n08;                  // 0x08
    char _unk0x09[0xB];
    int n14;                            // 0x14
    char _unk0x18[0x8];
};
struct Object_140D9B510_1
{
    int n00;                            // 0x00
    char _unk0x04[0x4];
    void* p08;                          // 0x08
    unsigned char n10;                  // 0x10
    unsigned char n11;                  // 0x11
    unsigned char n12;                  // 0x12
    unsigned char n13;                  // 0x13
    char _unk0x14[0x2FC];
    void* p310;                         // 0x310
};
struct Object_140D9B510_2
{
    void* p00;                          // 0x00
    unsigned char n08;                  // 0x08
    char _unk0x09[0x7];
};
struct Object_140D9B510_3
{
    void* p00;                          // 0x00
    int n08;                            // 0x08
    int n0C;                            // 0x0C
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    int n20;                            // 0x20
    unsigned char n24;                  // 0x24
};
struct Object_140D9B510_4
{
    char _unk0x00[0x21D8];
    void* p21E0;                        // 0x21D8
};

extern Object_140DA27D0 g_00000001499D8730[];   // 0x00000001499D8730
extern int g_00000001499D8BD0;   // 0x00000001499D8BD0
extern int g_00000001499D8BD4;   // 0x00000001499D8BD4
extern char g_00000001499D8BF0[];   // 0x00000001499D8BF0
unsigned int SEED_RollRandomNumber(D2SeedStrc*);   // 0x00000001403A9280
void* sub_00000001409A53E0();   // 0x00000001409A53E0
void sub_0000000140A3EBC0(Object_140A3EBC0*);   // 0x0000000140A3EBC0
void sub_0000000140A3EC10(D2SeedStrc*, int);   // 0x0000000140A3EC10
void* sub_0000000140BA5230(void*);   // 0x0000000140BA5230
void sub_0000000140DA18F0(void*, void*, int, unsigned char);   // 0x0000000140DA18F0
void* sub_0000000140DA5050(void*);   // 0x0000000140DA5050
void* sub_0000000140DA50E0(void*);   // 0x0000000140DA50E0
void* sub_0000000141A00380();   // 0x0000000141A00380

// 0x0000000140D9B510
void GAME_InitQuestManager(Object_140D9B510_4* pArg1)
{
    void* pLocal1 = 0;
    Object_140D9B510_1* pLocal2 = 0;
    int nLocal3 = 0;
    for (; nLocal3 < g_00000001499D8BD0; ++nLocal3)
    {
        pLocal2 = (Object_140D9B510_1*)sub_0000000140DA50E0(sub_0000000141A00380());
        sub_0000000140DA18F0(pLocal2, pArg1, ((Object_140D9B510*)g_00000001499D8730)[nLocal3].n14, ((Object_140D9B510*)g_00000001499D8730)[nLocal3].n08);
        pLocal2->p310 = pLocal1;
        pLocal1 = pLocal2;
        if (((Object_140D9B510*)g_00000001499D8730)[nLocal3].p00)
        {
            void* pLocal4 = ((Object_140D9B510*)g_00000001499D8730)[nLocal3].p00;
            ((void (*)(void*))pLocal4)(pLocal2);
        }
    }
    nLocal3 = 0;
    for (; nLocal3 < g_00000001499D8BD4; ++nLocal3)
    {
        pLocal2 = (Object_140D9B510_1*)sub_0000000140DA50E0(sub_0000000141A00380());
        pLocal2->n00 = nLocal3 + 37;
        pLocal2->p08 = pArg1;
        pLocal2->n12 = 1;
        pLocal2->n13 = 0;
        pLocal2->n11 = 0;
        pLocal2->n10 = ((Object_140D9B510_2*)g_00000001499D8BF0)[nLocal3].n08;
        pLocal2->p310 = pLocal1;
        pLocal1 = pLocal2;
        if (((Object_140D9B510_2*)g_00000001499D8BF0)[nLocal3].p00)
        {
            void* pLocal5 = ((Object_140D9B510_2*)g_00000001499D8BF0)[nLocal3].p00;
            ((void (*)(void*))pLocal5)(pLocal2);
        }
    }
    Object_140D9B510_3* pLocal6 = (Object_140D9B510_3*)sub_0000000140DA5050(sub_0000000141A00380());
    pLocal6->n0C = 0;
    pLocal6->p00 = pLocal2;
    pLocal6->p18 = 0;
    pLocal6->n20 = 0;
    sub_0000000140A3EBC0((Object_140A3EBC0*)(&pLocal6->n24));
    sub_0000000140A3EC10((D2SeedStrc*)(&pLocal6->n24), SEED_RollRandomNumber((D2SeedStrc*)sub_0000000140BA5230(pArg1)));
    pLocal6->n08 = 0;
    pLocal6->p10 = sub_00000001409A53E0();
    pArg1->p21E0 = pLocal6;
}
