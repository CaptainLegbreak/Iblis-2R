// iblis: std:c++17
// The "Default Key Bindings" setting: built on first use, then its range (0 to 2) and range validator set on every call.
struct Callable_00000001400AA810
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
struct Function_00000001400AA810
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_00000001400AA810(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400AA810(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400AA810(Function_00000001400AA810&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400AA810& operator=(Function_00000001400AA810&& tOther);   // 0x00000001407D6AF0
    ~Function_00000001400AA810()
    {
        Callable_00000001400AA810* pTarget = (nWord & 1) ? (Callable_00000001400AA810*)(nWord & ~1ull) : (Callable_00000001400AA810*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001400AA810
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400AA810& operator=(int n)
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

struct Range_00000001400AA810
{
    int nMin;
    int nMax;
};

struct Setting_00000001400A4060
{
    Setting_00000001400A4060(const char* szName, Function_00000001400AA810 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A4060();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001400AA810 tMin;              // +0x34
    OptionalInt_00000001400AA810 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400AA810 tValidator;           // +0xC8
    Function_00000001400AA810 tOnSet;               // +0xF0
    Function_00000001400AA810 tOnReset;             // +0x118
    void SetHandlers(Function_00000001400AA810 tSet, Function_00000001400AA810 tReset)
    {
        tOnSet = (Function_00000001400AA810&&)tSet;
        tOnReset = (Function_00000001400AA810&&)tReset;
    }
};

// 0x00000001417193F0
extern const char g_00000001417193F0[];
// 0x0000000141758948
extern const char g_0000000141758948[];
// 0x000000014171ABD8
extern const char g_000000014171ABD8[];

// 0x00000001400AA810
Setting_00000001400A4060* sub_00000001400AA810()
{
    static Setting_00000001400A4060 s_tSetting("Default Key Bindings", Function_00000001400AA810(g_00000001417193F0));
    s_tSetting.nFlags = 0;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 2;
    Range_00000001400AA810 tRange = { 0, 2 };
    s_tSetting.tValidator = Function_00000001400AA810(g_0000000141758948, *(unsigned long long*)&tRange);
    s_tSetting.SetHandlers(Function_00000001400AA810(g_000000014171ABD8), Function_00000001400AA810(g_000000014171ABD8));
    return &s_tSetting;
}
