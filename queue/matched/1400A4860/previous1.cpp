// iblis: std:c++17
// The "Resolution Scale" setting: built on first use, then its range (50 to 200) and range validator set on every call.
struct Callable_00000001400A4860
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
struct Function_00000001400A4860
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_00000001400A4860(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400A4860(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400A4860(Function_00000001400A4860&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400A4860& operator=(Function_00000001400A4860&& tOther);   // 0x00000001407D6AF0
    ~Function_00000001400A4860()
    {
        Callable_00000001400A4860* pTarget = (nWord & 1) ? (Callable_00000001400A4860*)(nWord & ~1ull) : (Callable_00000001400A4860*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001400A4860
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400A4860& operator=(int n)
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

struct Range_00000001400A4860
{
    int nMin;
    int nMax;
};

struct Setting_00000001400A4860
{
    Setting_00000001400A4860(const char* szName, Function_00000001400A4860 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A4860();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001400A4860 tMin;              // +0x34
    OptionalInt_00000001400A4860 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400A4860 tValidator;           // +0xC8
};

// 0x000000014171A0E8
extern const char g_000000014171A0E8[];
// 0x0000000141758948
extern const char g_0000000141758948[];

// 0x00000001400A4860
Setting_00000001400A4860* sub_00000001400A4860()
{
    static Setting_00000001400A4860 s_tSetting("Resolution Scale", Function_00000001400A4860(g_000000014171A0E8));
    s_tSetting.nFlags = 100;
    s_tSetting.tMin = 50;
    s_tSetting.tMax = 200;
    Range_00000001400A4860 tRange = { 50, 200 };
    s_tSetting.tValidator = Function_00000001400A4860(g_0000000141758948, *(unsigned long long*)&tRange);
    return &s_tSetting;
}
