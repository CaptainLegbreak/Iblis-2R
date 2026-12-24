// iblis: std:c++17
// The "Controller Weapon Swap Separate Bindings" setting, built on first use.
struct Callable_0000000140098FB0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_0000000140098FB0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_0000000140098FB0(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140098FB0(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140098FB0(Function_0000000140098FB0&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140098FB0& operator=(Function_0000000140098FB0&& tOther);   // 0x00000001407659D0
    ~Function_0000000140098FB0()
    {
        Callable_0000000140098FB0* pTarget = (nWord & 1) ? (Callable_0000000140098FB0*)(nWord & ~1ull) : (Callable_0000000140098FB0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_0000000140098FB0
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140098FB0& operator=(int n)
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

struct Range_0000000140098FB0
{
    int nMin;
    int nMax;
};

struct Setting_0000000140093760
{
    Setting_0000000140093760(const char* szName, Function_0000000140098FB0 tOnChange);   // 0x00000001400933B0
    ~Setting_0000000140093760();   // 0x00000001400934B0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140098FB0 tMin;              // +0x34
    OptionalInt_0000000140098FB0 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140098FB0 tValidator;           // +0xC8
};

// 0x000000014162D4B0
extern const char g_000000014162D4B0[];

// 0x0000000140098FB0
Setting_0000000140093760* sub_0000000140098FB0()
{
    static Setting_0000000140093760 s_tSetting("Controller Weapon Swap Separate Bindings", Function_0000000140098FB0(g_000000014162D4B0));
    s_tSetting.nFlags = 0;
    return &s_tSetting;
}
