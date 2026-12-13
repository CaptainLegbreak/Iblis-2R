// iblis: std:c++17
// The "Shadow Quality" setting: built on first use, then its range (1 to 4) and range validator set on every call.
struct Callable_00000001400A6340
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
struct Function_00000001400A6340
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_00000001400A6340(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400A6340(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400A6340(Function_00000001400A6340&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400A6340& operator=(Function_00000001400A6340&& tOther);   // 0x00000001407D6AF0
    ~Function_00000001400A6340()
    {
        Callable_00000001400A6340* pTarget = (nWord & 1) ? (Callable_00000001400A6340*)(nWord & ~1ull) : (Callable_00000001400A6340*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001400A6340
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400A6340& operator=(int n)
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

struct Range_00000001400A6340
{
    int nMin;
    int nMax;
};

struct Setting_00000001400A6340
{
    Setting_00000001400A6340(const char* szName, Function_00000001400A6340 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A6340();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001400A6340 tMin;              // +0x34
    OptionalInt_00000001400A6340 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400A6340 tValidator;           // +0xC8
    Function_00000001400A6340 tOnSet;               // +0xF0
    Function_00000001400A6340 tOnReset;             // +0x118
    void SetHandlers(Function_00000001400A6340 tSet, Function_00000001400A6340 tReset)
    {
        tOnSet = (Function_00000001400A6340&&)tSet;
        tOnReset = (Function_00000001400A6340&&)tReset;
    }
};

// 0x000000014171A2C8
extern const char g_000000014171A2C8[];
// 0x0000000141758948
extern const char g_0000000141758948[];
// 0x000000014171A3B8
extern const char g_000000014171A3B8[];
// 0x000000014171A448
extern const char g_000000014171A448[];

// 0x00000001400A6340
Setting_00000001400A6340* sub_00000001400A6340()
{
    static Setting_00000001400A6340 s_tSetting("Shadow Quality", Function_00000001400A6340(g_000000014171A2C8));
    s_tSetting.nFlags = 3;
    s_tSetting.tMin = 1;
    s_tSetting.tMax = 4;
    Range_00000001400A6340 tRange = { 1, 4 };
    s_tSetting.tValidator = Function_00000001400A6340(g_0000000141758948, *(unsigned long long*)&tRange);
    s_tSetting.SetHandlers(Function_00000001400A6340(g_000000014171A3B8), Function_00000001400A6340(g_000000014171A448));
    return &s_tSetting;
}
