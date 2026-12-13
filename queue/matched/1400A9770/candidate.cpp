// iblis: std:c++17
// The "Color Blind Strength" setting: built on first use, then its range (0 to 100) and range validator set on every call.
struct Callable_00000001400A9770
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
struct Function_00000001400A9770
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_00000001400A9770(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400A9770(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400A9770(Function_00000001400A9770&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400A9770& operator=(Function_00000001400A9770&& tOther);   // 0x00000001407D6AF0
    ~Function_00000001400A9770()
    {
        Callable_00000001400A9770* pTarget = (nWord & 1) ? (Callable_00000001400A9770*)(nWord & ~1ull) : (Callable_00000001400A9770*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001400A9770
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400A9770& operator=(int n)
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

struct Range_00000001400A9770
{
    int nMin;
    int nMax;
};

struct Setting_00000001400A9770
{
    Setting_00000001400A9770(const char* szName, Function_00000001400A9770 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A9770();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001400A9770 tMin;              // +0x34
    OptionalInt_00000001400A9770 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400A9770 tValidator;           // +0xC8
};

// 0x000000014171AB48
extern const char g_000000014171AB48[];
// 0x0000000141758948
extern const char g_0000000141758948[];

// 0x00000001400A9770
Setting_00000001400A9770* sub_00000001400A9770()
{
    static Setting_00000001400A9770 s_tSetting("Color Blind Strength", Function_00000001400A9770(g_000000014171AB48));
    s_tSetting.nFlags = 100;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 100;
    Range_00000001400A9770 tRange = { 0, 100 };
    s_tSetting.tValidator = Function_00000001400A9770(g_0000000141758948, *(unsigned long long*)&tRange);
    return &s_tSetting;
}
