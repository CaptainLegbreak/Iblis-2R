// iblis: std:c++17
// The "Default Key Bindings" setting: built on first use, then its range (0 to 2) and range validator set on every call.
struct Callable_0000000140099C40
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
struct Function_0000000140099C40
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_0000000140099C40(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140099C40(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140099C40(Function_0000000140099C40&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140099C40& operator=(Function_0000000140099C40&& tOther);   // 0x00000001407659D0
    ~Function_0000000140099C40()
    {
        Callable_0000000140099C40* pTarget = (nWord & 1) ? (Callable_0000000140099C40*)(nWord & ~1ull) : (Callable_0000000140099C40*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_0000000140099C40
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140099C40& operator=(int n)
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

struct Range_0000000140099C40
{
    int nMin;
    int nMax;
};

struct Setting_0000000140093760
{
    Setting_0000000140093760(const char* szName, Function_0000000140099C40 tOnChange);   // 0x00000001400933B0
    ~Setting_0000000140093760();   // 0x00000001400934B0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140099C40 tMin;              // +0x34
    OptionalInt_0000000140099C40 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140099C40 tValidator;           // +0xC8
    Function_0000000140099C40 tOnSet;               // +0xF0
    Function_0000000140099C40 tOnReset;             // +0x118
    void SetHandlers(Function_0000000140099C40 tSet, Function_0000000140099C40 tReset)
    {
        tOnSet = (Function_0000000140099C40&&)tSet;
        tOnReset = (Function_0000000140099C40&&)tReset;
    }
};

// 0x000000014162D4B0
extern const char g_000000014162D4B0[];
// 0x000000014166B7E8
extern const char g_000000014166B7E8[];
// 0x000000014162EC40
extern const char g_000000014162EC40[];

// 0x0000000140099C40
Setting_0000000140093760* sub_0000000140099C40()
{
    static Setting_0000000140093760 s_tSetting("Default Key Bindings", Function_0000000140099C40(g_000000014162D4B0));
    s_tSetting.nFlags = 0;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 2;
    Range_0000000140099C40 tRange = { 0, 2 };
    s_tSetting.tValidator = Function_0000000140099C40(g_000000014166B7E8, *(unsigned long long*)&tRange);
    s_tSetting.SetHandlers(Function_0000000140099C40(g_000000014162EC40), Function_0000000140099C40(g_000000014162EC40));
    return &s_tSetting;
}
