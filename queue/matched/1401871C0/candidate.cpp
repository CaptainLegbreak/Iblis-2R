// The constructor of the widget whose destructor is 0x140186870.
struct Slot_140154ED0
{
    unsigned long long aData[5];

    Slot_140154ED0();   // 0x000000014005EDF0
};
struct sub_00000001405FD100_Object
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x458 - 0x8];
    bool b458;                              // 0x458
    char unk0x459[0xA88 - 0x459];

    sub_00000001405FD100_Object(void* pFirst, void* pSecond);   // 0x00000001405FD100
};
extern const char g_0000000141633970[];   // 0x0000000141633970
static char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Color_1401871C0
{
    float r, g, b, a;
};
// Installs the class's vtable before the members are built, as the compiler does for a class with virtual functions.
struct Vtable_1401871C0 : sub_00000001405FD100_Object
{
    Vtable_1401871C0(void* pFirst, void* pSecond) : sub_00000001405FD100_Object(pFirst, pSecond) { pVtbl = g_0000000141633970; }
};
struct Object_1401871C0 : Vtable_1401871C0
{
    int nA88;                               // 0xA88
    Color_1401871C0 tColorA8C;              // 0xA8C
    Color_1401871C0 tColorA9C;              // 0xA9C
    Color_1401871C0 tColorAAC;              // 0xAAC
    Color_1401871C0 tColorABC;              // 0xABC
    Color_1401871C0 tColorACC;              // 0xACC
    Color_1401871C0 tColorADC;              // 0xADC
    void* pAF0;                             // 0xAF0
    void* pAF8;                             // 0xAF8
    void* pB00;                             // 0xB00
    int nSkillId;                           // 0xB08
    int nOwnerGUID;                         // 0xB0C
    void* pB10;                             // 0xB10
    int nB18;                               // 0xB18
    Slot_140154ED0 aSlots[9];               // 0xB20
    void* pC88;                             // 0xC88
    bool bC90;                              // 0xC90
    int nC94;                               // 0xC94
    bool bC98;                              // 0xC98

    Object_1401871C0(void* pFirst, void* pSecond);
};

// 0x00000001401871C0
Object_1401871C0::Object_1401871C0(void* pFirst, void* pSecond)
    : Vtable_1401871C0(pFirst, pSecond), nA88(0), tColorA8C{ 1.0f, 1.0f, 1.0f, 1.0f }, tColorA9C{ 0.78f, 0.7f, 0.47f, 1.0f },
      tColorAAC{ 1.0f, 0.3f, 0.3f, 1.0f }, tColorABC{ 1.0f, 0.3f, 0.3f, 1.0f }, tColorACC{ 1.0f, 0.3f, 0.3f, 1.0f },
      tColorADC{ 1.0f, 0.3f, 0.3f, 1.0f }, pAF0(nullptr), pAF8(nullptr), pB00(nullptr), nSkillId(-1), nOwnerGUID(-1), pB10(nullptr), nB18(-1),
      pC88(nullptr), bC90(false), nC94(-1), bC98(false)
{
    if (g_0000000141DCF25F)
        b458 = false;
}
