// iblis: std:c++17
// The "Texture Anisotropy" setting: built on first use, then its range (0 to 4) and range validator set on every call.
struct Callable_0000000140095100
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
struct Function_0000000140095100
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_0000000140095100(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140095100(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140095100(Function_0000000140095100&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140095100& operator=(Function_0000000140095100&& tOther);   // 0x00000001407659D0
    ~Function_0000000140095100()
    {
        Callable_0000000140095100* pTarget = (nWord & 1) ? (Callable_0000000140095100*)(nWord & ~1ull) : (Callable_0000000140095100*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_0000000140095100
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140095100& operator=(int n)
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

struct Range_0000000140095100
{
    int nMin;
    int nMax;
};

struct Setting_0000000140093760
{
    Setting_0000000140093760(const char* szName, Function_0000000140095100 tOnChange);   // 0x00000001400933B0
    ~Setting_0000000140093760();   // 0x00000001400934B0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140095100 tMin;              // +0x34
    OptionalInt_0000000140095100 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140095100 tValidator;           // +0xC8
};

// 0x000000014162DD30
extern const char g_000000014162DD30[];
// 0x000000014166B7E8
extern const char g_000000014166B7E8[];

// 0x0000000140095100
Setting_0000000140093760* sub_0000000140095100()
{
    static Setting_0000000140093760 s_tSetting("Texture Anisotropy", Function_0000000140095100(g_000000014162DD30));
    s_tSetting.nFlags = 1;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 4;
    Range_0000000140095100 tRange = { 0, 4 };
    s_tSetting.tValidator = Function_0000000140095100(g_000000014166B7E8, *(unsigned long long*)&tRange);
    return &s_tSetting;
}
