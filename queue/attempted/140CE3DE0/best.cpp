// iblis: std:c++17
// The "Gamma" setting: built on first use, then its range (55 to 255) and range validator set on every call.
struct Callable_0000000140CE3DE0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_0000000140CE3DE0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_0000000140CE3DE0(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140CE3DE0(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140CE3DE0(Function_0000000140CE3DE0&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140CE3DE0& operator=(Function_0000000140CE3DE0&& tOther);   // 0x00000001407D6AF0
    ~Function_0000000140CE3DE0()
    {
        Callable_0000000140CE3DE0* pTarget = (nWord & 1) ? (Callable_0000000140CE3DE0*)(nWord & ~1ull) : (Callable_0000000140CE3DE0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_0000000140CE3DE0
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140CE3DE0& operator=(int n)
    {
        if (bHasValue)
            nValue = n;
        else
        {
            nValue = n;
            bHasValue = true;
        }
        return *this;
    }
};

struct Range_0000000140CE3DE0
{
    int nMin;
    int nMax;
};

struct Setting_00000001400A4060
{
    Setting_00000001400A4060(const char* szName, Function_0000000140CE3DE0 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A4060();   // 0x00000001400A3DB0
    const void* pVtbl;                // +0x00
    char pad08[0x28];
    int nFlags;                       // +0x30
    OptionalInt_0000000140CE3DE0 tMin;              // +0x34
    OptionalInt_0000000140CE3DE0 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140CE3DE0 tValidator;           // +0xC8
};

void sub_0000000140152D20();   // 0x0000000140152D20
// 0x0000000141719FC8
extern const char g_0000000141719FC8[];
// 0x000000014171A5A0
extern const char g_000000014171A5A0[];
// 0x0000000141758948
extern const char g_0000000141758948[];

struct GammaSetting_140CE3DE0 : Setting_00000001400A4060
{
    GammaSetting_140CE3DE0() : Setting_00000001400A4060("Gamma", Function_0000000140CE3DE0(g_0000000141719FC8, (unsigned long long)sub_0000000140152D20))
    {
        pVtbl = g_000000014171A5A0;
    }
};

// 0x0000000140CE3DE0
Setting_00000001400A4060* sub_0000000140CE3DE0()
{
    static GammaSetting_140CE3DE0 s_tSetting;
    s_tSetting.nFlags = 155;
    s_tSetting.tMin = 55;
    s_tSetting.tMax = 255;
    Range_0000000140CE3DE0 tRange = { 55, 255 };
    s_tSetting.tValidator = Function_0000000140CE3DE0(g_0000000141758948, *(unsigned long long*)&tRange);
    return &s_tSetting;
}
