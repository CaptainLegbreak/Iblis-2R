// iblis: std:c++17
// The "Atmospherics Quality" setting: built on first use, then its range (2 to 4) and range validator set on every call.
struct Callable_00000001400956C0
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
struct Function_00000001400956C0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_00000001400956C0(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400956C0(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400956C0(Function_00000001400956C0&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400956C0& operator=(Function_00000001400956C0&& tOther);   // 0x00000001407659D0
    ~Function_00000001400956C0()
    {
        Callable_00000001400956C0* pTarget = (nWord & 1) ? (Callable_00000001400956C0*)(nWord & ~1ull) : (Callable_00000001400956C0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001400956C0
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400956C0& operator=(int n)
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

struct Range_00000001400956C0
{
    int nMin;
    int nMax;
};

struct Setting_0000000140093760
{
    Setting_0000000140093760(const char* szName, Function_00000001400956C0 tOnChange);   // 0x00000001400933B0
    ~Setting_0000000140093760();   // 0x00000001400934B0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001400956C0 tMin;              // +0x34
    OptionalInt_00000001400956C0 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400956C0 tValidator;           // +0xC8
    Function_00000001400956C0 tOnSet;               // +0xF0
    Function_00000001400956C0 tOnReset;             // +0x118
    void SetHandlers(Function_00000001400956C0 tSet, Function_00000001400956C0 tReset)
    {
        tOnSet = (Function_00000001400956C0&&)tSet;
        tOnReset = (Function_00000001400956C0&&)tReset;
    }
};

// 0x000000014162E358
extern const char g_000000014162E358[];
// 0x000000014166B7E8
extern const char g_000000014166B7E8[];
// 0x000000014162DBE0
extern const char g_000000014162DBE0[];
// 0x000000014162DD60
extern const char g_000000014162DD60[];

// 0x00000001400956C0
Setting_0000000140093760* sub_00000001400956C0()
{
    static Setting_0000000140093760 s_tSetting("Atmospherics Quality", Function_00000001400956C0(g_000000014162E358));
    s_tSetting.nFlags = 4;
    s_tSetting.tMin = 2;
    s_tSetting.tMax = 4;
    Range_00000001400956C0 tRange = { 2, 4 };
    s_tSetting.tValidator = Function_00000001400956C0(g_000000014166B7E8, *(unsigned long long*)&tRange);
    s_tSetting.SetHandlers(Function_00000001400956C0(g_000000014162DBE0), Function_00000001400956C0(g_000000014162DD60));
    return &s_tSetting;
}
