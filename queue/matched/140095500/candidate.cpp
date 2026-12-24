// iblis: std:c++17
// The "Environment Detail" setting: built on first use, then its range (2 to 5) and range validator set on every call.
struct Callable_0000000140095500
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
struct Function_0000000140095500
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_0000000140095500(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140095500(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140095500(Function_0000000140095500&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140095500& operator=(Function_0000000140095500&& tOther);   // 0x00000001407659D0
    ~Function_0000000140095500()
    {
        Callable_0000000140095500* pTarget = (nWord & 1) ? (Callable_0000000140095500*)(nWord & ~1ull) : (Callable_0000000140095500*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_0000000140095500
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140095500& operator=(int n)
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

struct Range_0000000140095500
{
    int nMin;
    int nMax;
};

struct Setting_0000000140093760
{
    Setting_0000000140093760(const char* szName, Function_0000000140095500 tOnChange);   // 0x00000001400933B0
    ~Setting_0000000140093760();   // 0x00000001400934B0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140095500 tMin;              // +0x34
    OptionalInt_0000000140095500 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140095500 tValidator;           // +0xC8
    Function_0000000140095500 tOnSet;               // +0xF0
    Function_0000000140095500 tOnReset;             // +0x118
    void SetHandlers(Function_0000000140095500 tSet, Function_0000000140095500 tReset)
    {
        tOnSet = (Function_0000000140095500&&)tSet;
        tOnReset = (Function_0000000140095500&&)tReset;
    }
};

// 0x000000014162E1E0
extern const char g_000000014162E1E0[];
// 0x000000014166B7E8
extern const char g_000000014166B7E8[];
// 0x000000014162DBE0
extern const char g_000000014162DBE0[];
// 0x000000014162DD60
extern const char g_000000014162DD60[];

// 0x0000000140095500
Setting_0000000140093760* sub_0000000140095500()
{
    static Setting_0000000140093760 s_tSetting("Environment Detail", Function_0000000140095500(g_000000014162E1E0));
    s_tSetting.tMin = 2;
    s_tSetting.tMax = 5;
    Range_0000000140095500 tRange = { 2, 5 };
    s_tSetting.tValidator = Function_0000000140095500(g_000000014166B7E8, *(unsigned long long*)&tRange);
    s_tSetting.nFlags = 4;
    s_tSetting.SetHandlers(Function_0000000140095500(g_000000014162DBE0), Function_0000000140095500(g_000000014162DD60));
    return &s_tSetting;
}
