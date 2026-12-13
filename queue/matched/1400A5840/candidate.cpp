// iblis: std:c++17
// The "Texture Quality" setting: built on first use, then its range (2 to 5) and range validator set on every call.
struct Callable_00000001400A5840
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
struct Function_00000001400A5840
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_00000001400A5840(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400A5840(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400A5840(Function_00000001400A5840&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400A5840& operator=(Function_00000001400A5840&& tOther);   // 0x00000001407D6AF0
    ~Function_00000001400A5840()
    {
        Callable_00000001400A5840* pTarget = (nWord & 1) ? (Callable_00000001400A5840*)(nWord & ~1ull) : (Callable_00000001400A5840*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001400A5840
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400A5840& operator=(int n)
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

struct Range_00000001400A5840
{
    int nMin;
    int nMax;
};

struct Setting_00000001400A5840
{
    Setting_00000001400A5840(const char* szName, Function_00000001400A5840 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A5840();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001400A5840 tMin;              // +0x34
    OptionalInt_00000001400A5840 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400A5840 tValidator;           // +0xC8
    Function_00000001400A5840 tOnSet;               // +0xF0
    Function_00000001400A5840 tOnReset;             // +0x118
    void SetHandlers(Function_00000001400A5840 tSet, Function_00000001400A5840 tReset)
    {
        tOnSet = (Function_00000001400A5840&&)tSet;
        tOnReset = (Function_00000001400A5840&&)tReset;
    }
};

// 0x000000014171A148
extern const char g_000000014171A148[];
// 0x0000000141758948
extern const char g_0000000141758948[];
// 0x0000000141719F08
extern const char g_0000000141719F08[];
// 0x000000014171A088
extern const char g_000000014171A088[];

// 0x00000001400A5840
Setting_00000001400A5840* sub_00000001400A5840()
{
    static Setting_00000001400A5840 s_tSetting("Texture Quality", Function_00000001400A5840(g_000000014171A148));
    s_tSetting.nFlags = 4;
    s_tSetting.tMin = 2;
    s_tSetting.tMax = 5;
    Range_00000001400A5840 tRange = { 2, 5 };
    s_tSetting.tValidator = Function_00000001400A5840(g_0000000141758948, *(unsigned long long*)&tRange);
    s_tSetting.SetHandlers(Function_00000001400A5840(g_0000000141719F08), Function_00000001400A5840(g_000000014171A088));
    return &s_tSetting;
}
