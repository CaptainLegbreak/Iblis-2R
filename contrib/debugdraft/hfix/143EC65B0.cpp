// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.

struct D2InventoryStrc;
struct ImVec2;
struct ItemData;
struct Object_1403D4670;
struct Object_143EC65B0;
struct Object_143EC65B0_1;
struct Object_143EC65B0_2;
struct Object_143EC65B0_3;
struct UNIT;
struct Object_143EC65B0_3
{
    void* _unk0x00[3];
};
struct Object_143EC65B0_2
{
    void* _unk0x00[2];
};
struct Object_143EC65B0_1
{
    void* _unk0x00[2];
};
struct Object_143EC65B0
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x7];
    void* p08;                              // 0x08
    unsigned int n10;                       // 0x10
    char _unk0x14[0x4];
    void* p18;                              // 0x18
};
struct UNIT
{
    char _unk0x00[0x8];
    unsigned int n08;                       // 0x08
};
struct ItemData
{
    char _unk0x00[0x9C];
    unsigned char nA4;                      // 0x9C
};

bool bcIsStrNullOrEmpty(char*);   // 0x0000000140362310
int sub_0000000140367E00();   // 0x0000000140367E00
UNIT* UnitGetControl(int);   // 0x000000014039CEC0
void* sub_000000014039EFD0(void*);   // 0x000000014039EFD0
void* sub_00000001403BE340(void*, void*);   // 0x00000001403BE340
void* sub_00000001403D4670(Object_1403D4670*, float, float);   // 0x00000001403D4670
void* sub_00000001403D46C0(void*, float, float, float, float);   // 0x00000001403D46C0
void sub_00000001404820D0(unsigned char, int, int, int, int, int, int);   // 0x00000001404820D0
int UnitGetIdEx(UNIT*, char const*, int);   // 0x00000001409F3D30
D2InventoryStrc* UnitGetInventoryEx(UNIT*, char const*, int);   // 0x00000001409F4B40
ItemData* UnitGetItemData(UNIT*);   // 0x00000001409F4C50
// iblis: differs the class name of a placeholder constructor is not the function's name
UNIT* INVENTORY_GetFirstItem(D2InventoryStrc const*);   // 0x0000000140A6F520
void* sub_0000000140A72320(UNIT*);   // 0x0000000140A72320
bool sub_0000000140C6BFE0(void*);   // 0x0000000140C6BFE0
void* sub_0000000140C6C050(UNIT*);   // 0x0000000140C6C050
void sub_000000014294DFB0();   // 0x000000014294DFB0
void sub_000000014294E1E0();   // 0x000000014294E1E0
float sub_000000014294E2D0(void*, ...);   // 0x000000014294E2D0
float sub_000000014294E3C0(void*, void*, ...);   // 0x000000014294E3C0
bool sub_000000014294EC40(void*, void*);   // 0x000000014294EC40
bool sub_0000000142950570(void*, void*, int);   // 0x0000000142950570
float sub_0000000142951060();   // 0x0000000142951060
bool sub_0000000142959ED0(char const*, bool, int, ImVec2 const&);   // 0x0000000142959ED0
bool sub_0000000142991060(void*, void*, int);   // 0x0000000142991060
void sub_0000000142994530();   // 0x0000000142994530
void sub_0000000142996790(float, float);   // 0x0000000142996790
void sub_0000000142996A50();   // 0x0000000142996A50
void sub_0000000142996C10();   // 0x0000000142996C10
void sub_0000000142997560(int);   // 0x0000000142997560
void sub_00000001429975D0();   // 0x00000001429975D0
void sub_0000000142999430();   // 0x0000000142999430
void* sub_000000014299A6C0(void*, void*, void*, unsigned char, float);   // 0x000000014299A6C0

// 0x0000000143EC65B0
void sub_0000000143EC65B0(Object_143EC65B0* pArg1)
{
    if (!pArg1->n00)
        return;
    UNIT* pLocal1 = UnitGetControl(sub_0000000140367E00());
    if (!pLocal1)
    {
        if (sub_0000000142991060((void*)"Advanced Stash", &pArg1->n00, 0))
        {
            Object_143EC65B0_1 tLocal2;
            sub_000000014294E3C0(sub_00000001403D46C0(&tLocal2, 1.0f, 0.0f, 0.0f, 1.0f), (void*)"No active player unit found.");
        }
        sub_0000000142994530();
        return;
    }
    UNIT* pLocal3 = (UNIT*)sub_0000000140C6C050(pLocal1);
    if (!pLocal3)
    {
        if (sub_0000000142991060((void*)"Advanced Stash", &pArg1->n00, 0))
        {
            Object_143EC65B0_2 tLocal4;
            sub_000000014294E3C0(sub_00000001403D46C0(&tLocal4, 1.0f, 0.0f, 0.0f, 1.0f), (void*)"No advanced stash proxy unit found.");
        }
        sub_0000000142994530();
        return;
    }
    D2InventoryStrc* pLocal5 = UnitGetInventoryEx(pLocal1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Debug\\DebugAdvancedStash.cpp", 40);
    if (sub_0000000142991060((void*)"Advanced Stash", &pArg1->n00, 0))
    {
        if (sub_0000000142950570((void*)"Inventory Items", pArg1->p18, 0))
        {
            for (UNIT* pLocal6 = INVENTORY_GetFirstItem((D2InventoryStrc const*)pLocal5); pLocal6; pLocal6 = (UNIT*)sub_0000000140A72320(pLocal6))
            {
                bool bLocal7 = pLocal6->n08 == pArg1->n10 ? true : false;
                void* pLocal8 = sub_000000014039EFD0(pLocal6);
                if (bcIsStrNullOrEmpty((char*)pLocal8))
                    continue;
                if (!sub_0000000140C6BFE0(pLocal6))
                    continue;
                sub_0000000142997560(pLocal6->n08);
                void* pLocal9;
                if (sub_0000000142959ED0((char const*)pLocal8, bLocal7, 0, *(ImVec2 const*)sub_00000001403D4670((Object_1403D4670*)(&pLocal9), 0.0f, 0.0f)))
                {
                    pArg1->n10 = pLocal6->n08;
                    pArg1->p18 = pLocal8;
                }
                sub_00000001429975D0();
                if (bLocal7)
                    sub_0000000142999430();
            }
            sub_0000000142951060();
        }
        void* pLocal10;
        if (sub_000000014294EC40((void*)"Add", sub_00000001403D4670((Object_1403D4670*)(&pLocal10), 0.0f, 0.0f)))
        {
            if (pArg1->n10 > 0)
            {
                int nLocal11 = UnitGetIdEx(pLocal3, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Debug\\DebugAdvancedStash.cpp", 77);
                unsigned int nLocal12 = pArg1->n10;
                sub_00000001404820D0(99, 0, nLocal12, nLocal11, 0, 0, 0);
            }
            else
                pArg1->p08 = (void*)"Select an item above!";
            pArg1->n10 = 0;
            pArg1->p18 = (void*)"(Select an item...)";
        }
        if (!bcIsStrNullOrEmpty((char*)pArg1->p08))
        {
            void* pLocal13 = pArg1->p08;
            Object_143EC65B0_3 tLocal14;
            void* pLocal15 = sub_00000001403D46C0(&tLocal14, 1.0f, 0.0f, 0.0f, 1.0f);
            sub_000000014294E3C0(pLocal15, (void*)"%s", pLocal13);
        }
        sub_000000014294DFB0();
        D2InventoryStrc* pLocal16 = UnitGetInventoryEx(pLocal3, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Debug\\DebugAdvancedStash.cpp", 94);
        float fLocal17 = 0.0f;
        for (UNIT* pLocal18 = INVENTORY_GetFirstItem((D2InventoryStrc const*)pLocal16); pLocal18; pLocal18 = (UNIT*)sub_0000000140A72320(pLocal18))
        {
            void* pLocal19;
            fLocal17 = *(float*)sub_00000001403BE340(&fLocal17, sub_000000014299A6C0(&pLocal19, sub_000000014039EFD0(pLocal18), nullptr, 0, -1.0f));
        }
        for (UNIT* pLocal20 = INVENTORY_GetFirstItem((D2InventoryStrc const*)pLocal16); pLocal20; pLocal20 = (UNIT*)sub_0000000140A72320(pLocal20))
        {
            ItemData* pLocal21 = UnitGetItemData(pLocal20);
            sub_0000000142996A50();
            sub_000000014294E1E0();
            sub_000000014294E2D0((void*)"%s", sub_000000014039EFD0(pLocal20));
            sub_0000000142996790(fLocal17, 25.0f);
            sub_000000014294E2D0((void*)"%-3d", pLocal21->nA4);
            if (pLocal21->nA4)
            {
                sub_0000000142996790(0.0f, -1.0f);
                sub_0000000142997560(UnitGetIdEx(pLocal20, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Debug\\DebugAdvancedStash.cpp", 114));
                void* pLocal22;
                if (sub_000000014294EC40((void*)"Remove", sub_00000001403D4670((Object_1403D4670*)(&pLocal22), 0.0f, 0.0f)))
                {
                    int nLocal23 = UnitGetIdEx(pLocal3, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Debug\\DebugAdvancedStash.cpp", 117);
                    int nLocal24 = UnitGetIdEx(pLocal20, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Debug\\DebugAdvancedStash.cpp", 117);
                    sub_00000001404820D0(99, 1, nLocal24, nLocal23, 0, 0, 0);
                }
                sub_00000001429975D0();
            }
            sub_0000000142996C10();
        }
    }
    sub_0000000142994530();
}
