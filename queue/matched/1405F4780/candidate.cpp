// The values below are the Debug build's (0x1415D21A0 there); the clamps are the calls that this build inlines.

struct Less_1405F4780
{
    __forceinline bool operator()(const float& a, const float& b) const { return b > a; }
};

__forceinline const float& Clamp_1405F4780(const float& fValue, const float& fLow, const float& fHigh)
{
    if (Less_1405F4780()(fValue, fLow))
        return fLow;
    return Less_1405F4780()(fHigh, fValue) ? fHigh : fValue;
}

__forceinline void Set2_1405F4780(float& a, float& b, float x, float y)
{
    a = x;
    b = y;
}

// Four pairs of numbers from 0 to 1.
struct Ranges_1405F4780
{
    float f00;                              // 0x00
    float f04;                              // 0x04
    float f08;                              // 0x08
    float f0C;                              // 0x0C
    float f10;                              // 0x10
    float f14;                              // 0x14
    float f18;                              // 0x18
    float f1C;                              // 0x1C

    __forceinline void SetDefaults()
    {
        Set2_1405F4780(f00, f04, 0.0f, 0.0f);
        // non-original: a loop that runs once and does nothing; it keeps the first pair apart from the others
        for (int nOnce = 1; nOnce; --nOnce) {}
        Set2_1405F4780(f08, f0C, 1.0f, 1.0f);
        Set2_1405F4780(f10, f14, 0.5f, 0.5f);
        Set2_1405F4780(f18, f1C, 0.5f, 0.5f);
        f00 = Clamp_1405F4780(f00, 0.0f, 1.0f);
        f04 = Clamp_1405F4780(f00, 0.0f, 1.0f);
        f08 = Clamp_1405F4780(f08, 0.0f, 1.0f);
        f08 = Clamp_1405F4780(f08, 0.0f, 1.0f);
        f10 = Clamp_1405F4780(f10, 0.0f, 1.0f);
        f14 = Clamp_1405F4780(f10, 0.0f, 1.0f);
        f18 = Clamp_1405F4780(f18, 0.0f, 1.0f);
        f1C = Clamp_1405F4780(f18, 0.0f, 1.0f);
    }
};

struct Object_1405F4780
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x80];
    float f88;                              // 0x88
    float f8C;                              // 0x8C
    float f90;                              // 0x90
    Ranges_1405F4780 tRanges;               // 0x94
    float fB4;                              // 0xB4
    float fB8;                              // 0xB8
    float fBC;                              // 0xBC
    float fC0;                              // 0xC0
    float fC4;                              // 0xC4
    float fC8;                              // 0xC8
    float fCC;                              // 0xCC
    float fD0;                              // 0xD0
    float fD4;                              // 0xD4
    float fD8;                              // 0xD8
    int nDC;                                // 0xDC
    float fE0;                              // 0xE0
    float fE4;                              // 0xE4
    float fE8;                              // 0xE8
    float fEC;                              // 0xEC
    float fF0;                              // 0xF0
    float fF4;                              // 0xF4
    float fF8;                              // 0xF8
    float fFC;                              // 0xFC
    float f100;                             // 0x100
    float f104;                             // 0x104
};

extern char g_0000000141651448[];   // 0x0000000141651448
struct Object_1405F75A0;
Object_1405F75A0* sub_00000001405F75A0(Object_1405F75A0* pObject, char const* pName, void* pOwner);   // 0x00000001405F75A0

// The object, handed over as one pointer by value.
struct ObjectRef_1405F4780
{
    Object_1405F4780* p;                    // 0x00
};

// The constructor: the base's, then the default settings.
// 0x00000001405F4780
Object_1405F4780* sub_00000001405F4780(ObjectRef_1405F4780 tObject, char const* pName, void* pOwner)
{
    Object_1405F4780* const pObject = tObject.p;
    sub_00000001405F75A0((Object_1405F75A0*)pObject, pName, pOwner);
    pObject->pVtbl = g_0000000141651448;
    pObject->f88 = 0.4f;
    pObject->f8C = 0.6f;
    pObject->f90 = 200.0f;
    pObject->tRanges.SetDefaults();
    pObject->fB4 = 3.0f;
    pObject->fB8 = 256.0f;
    pObject->fBC = 16.0f;
    pObject->fC0 = 64.0f;
    pObject->fC4 = 0.5f;
    pObject->fC8 = 0.05f;
    pObject->fCC = 0.285f;
    pObject->fD0 = 0.5f;
    pObject->fD4 = 0.071f;
    pObject->fD8 = 0.25f;
    pObject->nDC = 48;
    pObject->fE0 = 0.1f;
    pObject->fE4 = 0.15f;
    pObject->fE8 = 48.0f;
    pObject->fEC = 96.0f;
    pObject->fF0 = 24.0f;
    pObject->fF4 = 0.4f;
    pObject->fF8 = 0.225f;
    pObject->fFC = 0.4f;
    pObject->f100 = 0.175f;
    pObject->f104 = 0.034f;
    return pObject;
}
