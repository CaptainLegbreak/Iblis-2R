// iblis: std:c++17
// The "Framerate Target" setting: built on first use, its value checked, then its range (0 to 300), its range validator and the final maximum
// (100) set on every call.
struct Callable_0000000140094A10
{
    virtual void Destroy(bool bFree) = 0;
    virtual int Invoke(const int& nValue) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_0000000140094A10
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_0000000140094A10(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140094A10(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140094A10(Function_0000000140094A10&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140094A10& operator=(Function_0000000140094A10&& tOther);   // 0x00000001407659D0
    Callable_0000000140094A10* Get() { return (nWord & 1) ? (Callable_0000000140094A10*)(nWord & ~1ull) : (Callable_0000000140094A10*)this; }
    int operator()(int nValue) { return (((const Tagged14005F1C0*)this)->bHeap ? (Callable_0000000140094A10*)(nWord & ~1ull) : (Callable_0000000140094A10*)this)->Invoke(nValue); }
    ~Function_0000000140094A10()
    {
        Callable_0000000140094A10* pTarget = Get();
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_0000000140094A10
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140094A10& operator=(int n)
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

struct Range_0000000140094A10
{
    int nMin;
    int nMax;
};

struct Setting_0000000140093760
{
    Setting_0000000140093760(const char* szName, Function_0000000140094A10 tOnChange);   // 0x00000001400933B0
    ~Setting_0000000140093760();   // 0x00000001400934B0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140094A10 tMin;              // +0x34
    OptionalInt_0000000140094A10 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140094A10 tValidator;           // +0xC8
    Function_0000000140094A10 tOnSet;               // +0xF0
    Function_0000000140094A10 tOnReset;             // +0x118
    // Puts the default, 0, in place of a value that the setting may not have.
    void Check()
    {
        if (!tOnReset(tValidator(nFlags)))
            nFlags = 0;
    }
    void SetHandlers(Function_0000000140094A10 tSet, Function_0000000140094A10 tReset)
    {
        tOnSet = (Function_0000000140094A10&&)tSet;
        tOnReset = (Function_0000000140094A10&&)tReset;
    }
};

extern const char g_000000014162DF70[];   // 0x000000014162DF70
extern const char g_000000014166B7E8[];   // 0x000000014166B7E8
extern void* g_000000014162E3E8[];   // 0x000000014162E3E8
int sub_00000001400947B0(int nValue);   // 0x00000001400947B0
int sub_00000001400947F0(int nValue);   // 0x00000001400947F0

// 0x0000000140094A10
Setting_0000000140093760* sub_0000000140094A10()
{
    static Setting_0000000140093760 s_tSetting("Framerate Target", Function_0000000140094A10(g_000000014162DF70));
    s_tSetting.Check();
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 300;
    Range_0000000140094A10 tRange = { 0, 300 };
    s_tSetting.tValidator = Function_0000000140094A10(g_000000014166B7E8, *(unsigned long long*)&tRange);
    s_tSetting.tMax = 100;
    s_tSetting.SetHandlers(Function_0000000140094A10(g_000000014162E3E8, (unsigned long long)&sub_00000001400947B0),
        Function_0000000140094A10(g_000000014162E3E8, (unsigned long long)&sub_00000001400947F0));
    return &s_tSetting;
}
