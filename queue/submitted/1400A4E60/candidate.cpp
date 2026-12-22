// iblis: std:c++17
// The "Blended Shadows" setting, built on first use.
struct Callable_00000001400A4E60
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
struct Function_00000001400A4E60
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_00000001400A4E60(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400A4E60(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400A4E60(Function_00000001400A4E60&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400A4E60& operator=(Function_00000001400A4E60&& tOther);   // 0x00000001407D6AF0
    ~Function_00000001400A4E60()
    {
        Callable_00000001400A4E60* pTarget = (nWord & 1) ? (Callable_00000001400A4E60*)(nWord & ~1ull) : (Callable_00000001400A4E60*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001400A4E60
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400A4E60& operator=(int n)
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

struct Range_00000001400A4E60
{
    int nMin;
    int nMax;
};

struct Setting_00000001400A4060
{
    Setting_00000001400A4060(const char* szName, Function_00000001400A4E60 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A4060();   // 0x00000001400A3DB0
    const void* pVtbl;                // +0x00
    char pad08[0x28];
    int nFlags;                       // +0x30
    OptionalInt_00000001400A4E60 tMin;              // +0x34
    OptionalInt_00000001400A4E60 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400A4E60 tValidator;           // +0xC8
};

void sub_00000001406CD320(int nValue);   // 0x00000001406CD320
// 0x0000000141719FC8
extern const char g_0000000141719FC8[];
// 0x000000014171A5A0
extern const char g_000000014171A5A0[];
// 0x0000000141758948
extern const char g_0000000141758948[];

struct BlendedShadowsSetting_1400A4E60 : Setting_00000001400A4060
{
    BlendedShadowsSetting_1400A4E60() : Setting_00000001400A4060("Blended Shadows", Function_00000001400A4E60(g_0000000141719FC8, (unsigned long long)sub_00000001406CD320))
    {
        pVtbl = g_000000014171A5A0;
    }
};

// 0x00000001400A4E60
Setting_00000001400A4060* sub_00000001400A4E60()
{
    static BlendedShadowsSetting_1400A4E60 s_tSetting;
    return &s_tSetting;
}
