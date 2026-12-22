// iblis: std:c++17
// The "Offline Difficulty Scaling" setting: built on first use, then its range (1 to 8) and range validator set on every call.
struct Callable_0000000140CA61B0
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
struct Function_0000000140CA61B0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_0000000140CA61B0(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140CA61B0(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140CA61B0(Function_0000000140CA61B0&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140CA61B0& operator=(Function_0000000140CA61B0&& tOther);   // 0x00000001407D6AF0
    ~Function_0000000140CA61B0()
    {
        Callable_0000000140CA61B0* pTarget = (nWord & 1) ? (Callable_0000000140CA61B0*)(nWord & ~1ull) : (Callable_0000000140CA61B0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_0000000140CA61B0
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140CA61B0& operator=(int n)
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

struct Range_0000000140CA61B0
{
    int nMin;
    int nMax;
};

struct Setting_00000001400A4060
{
    Setting_00000001400A4060(const char* szName, Function_0000000140CA61B0 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A4060();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140CA61B0 tMin;              // +0x34
    OptionalInt_0000000140CA61B0 tMax;              // +0x3C
    char pad44[0x70 - 0x44];
    bool bFlag70;                     // +0x70
    char pad71[0xC8 - 0x71];
    Function_0000000140CA61B0 tValidator;           // +0xC8
};

// 0x000000014171ABA8
extern const char g_000000014171ABA8[];
// 0x0000000141758948
extern const char g_0000000141758948[];

// 0x00000001400AA6E0
Setting_00000001400A4060* sub_00000001400AA6E0()
{
    static Setting_00000001400A4060 s_tSetting("Offline Difficulty Scaling", Function_0000000140CA61B0(g_000000014171ABA8));
    s_tSetting.tMin = 1;
    s_tSetting.tMax = 8;
    Range_0000000140CA61B0 tRange = { 1, 8 };
    s_tSetting.tValidator = Function_0000000140CA61B0(g_0000000141758948, *(unsigned long long*)&tRange);
    s_tSetting.nFlags = 1;
    s_tSetting.bFlag70 = true;
    return &s_tSetting;
}
