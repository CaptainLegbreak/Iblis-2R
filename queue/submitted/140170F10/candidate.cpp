// iblis: std:c++17
// The "Text to Speech" setting: built on first use, then its range (0 to 1) and range validator set on every call.
struct Callable_0000000140170F10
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
struct Function_0000000140170F10
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_0000000140170F10(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140170F10(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140170F10(Function_0000000140170F10&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140170F10& operator=(Function_0000000140170F10&& tOther);   // 0x00000001407D6AF0
    ~Function_0000000140170F10()
    {
        Callable_0000000140170F10* pTarget = (nWord & 1) ? (Callable_0000000140170F10*)(nWord & ~1ull) : (Callable_0000000140170F10*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_0000000140170F10
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140170F10& operator=(int n)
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

struct Range_0000000140170F10
{
    int nMin;
    int nMax;
};

struct Setting_0000000140170F10
{
    Setting_0000000140170F10(const char* szName, Function_0000000140170F10 tOnChange);   // 0x00000001400A3CB0
    ~Setting_0000000140170F10();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140170F10 tMin;              // +0x34
    OptionalInt_0000000140170F10 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140170F10 tValidator;           // +0xC8
};

// 0x00000001417193F0
extern const char g_00000001417193F0[];
// 0x0000000141758948
extern const char g_0000000141758948[];

// 0x0000000140170F10
Setting_0000000140170F10* sub_0000000140170F10()
{
    static Setting_0000000140170F10 s_tSetting("Text to Speech", Function_0000000140170F10(g_00000001417193F0));
    s_tSetting.nFlags = 0;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 1;
    Range_0000000140170F10 tRange = { 0, 1 };
    s_tSetting.tValidator = Function_0000000140170F10(g_0000000141758948, *(unsigned long long*)&tRange);
    return &s_tSetting;
}
