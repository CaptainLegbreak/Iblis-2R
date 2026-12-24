// The constructor of the widget whose destructor is 0x1401C8C90.
struct Slot_1401895E0
{
    unsigned long long aData[5];

    Slot_1401895E0();   // 0x000000014005EF60
};
struct sub_000000014066CA40_Object
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x458 - 0x8];
    bool b458;                              // 0x458
    char unk0x459[0xA88 - 0x459];

    sub_000000014066CA40_Object(void* pFirst, void* pSecond);   // 0x000000014066CA40
};
extern const char g_000000014171FBE8[];   // 0x000000014171FBE8
static char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Color_1401C95E0
{
    float r, g, b, a;
};
// Installs the class's vtable before the members are built, as the compiler does for a class with virtual functions.
struct Vtable_1401C95E0 : sub_000000014066CA40_Object
{
    Vtable_1401C95E0(void* pFirst, void* pSecond) : sub_000000014066CA40_Object(pFirst, pSecond) { pVtbl = g_000000014171FBE8; }
};
struct Object_1401C95E0 : Vtable_1401C95E0
{
    int nA88;                               // 0xA88
    Color_1401C95E0 tColorA8C;              // 0xA8C
    Color_1401C95E0 tColorA9C;              // 0xA9C
    Color_1401C95E0 tColorAAC;              // 0xAAC
    Color_1401C95E0 tColorABC;              // 0xABC
    Color_1401C95E0 tColorACC;              // 0xACC
    Color_1401C95E0 tColorADC;              // 0xADC
    void* pAF0;                             // 0xAF0
    void* pAF8;                             // 0xAF8
    void* pB00;                             // 0xB00
    int nSkillId;                           // 0xB08
    int nOwnerGUID;                         // 0xB0C
    void* pB10;                             // 0xB10
    int nB18;                               // 0xB18
    Slot_1401895E0 aSlots[9];               // 0xB20
    void* pC88;                             // 0xC88
    bool bC90;                              // 0xC90
    int nC94;                               // 0xC94
    bool bC98;                              // 0xC98

    Object_1401C95E0(void* pFirst, void* pSecond);
};

// 0x00000001401C95E0
Object_1401C95E0::Object_1401C95E0(void* pFirst, void* pSecond)
    : Vtable_1401C95E0(pFirst, pSecond), nA88(0), tColorA8C{ 1.0f, 1.0f, 1.0f, 1.0f }, tColorA9C{ 0.78f, 0.7f, 0.47f, 1.0f },
      tColorAAC{ 1.0f, 0.3f, 0.3f, 1.0f }, tColorABC{ 1.0f, 0.3f, 0.3f, 1.0f }, tColorACC{ 1.0f, 0.3f, 0.3f, 1.0f },
      tColorADC{ 1.0f, 0.3f, 0.3f, 1.0f }, pAF0(nullptr), pAF8(nullptr), pB00(nullptr), nSkillId(-1), nOwnerGUID(-1), pB10(nullptr), nB18(-1),
      pC88(nullptr), bC90(false), nC94(-1), bC98(false)
{
    if (g_0000000141EBE4B7)
        b458 = false;
}
