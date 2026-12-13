// iblis: std:c++17
// The "GreetingsSubtitles" setting, built on first use.
struct Callable_00000001400A9920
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
struct Function_00000001400A9920
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_00000001400A9920(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400A9920(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400A9920(Function_00000001400A9920&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400A9920& operator=(Function_00000001400A9920&& tOther);   // 0x00000001407D6AF0
    ~Function_00000001400A9920()
    {
        Callable_00000001400A9920* pTarget = (nWord & 1) ? (Callable_00000001400A9920*)(nWord & ~1ull) : (Callable_00000001400A9920*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001400A9920
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400A9920& operator=(int n)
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

struct Range_00000001400A9920
{
    int nMin;
    int nMax;
};

struct Setting_00000001400A9920
{
    Setting_00000001400A9920(const char* szName, Function_00000001400A9920 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A9920();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001400A9920 tMin;              // +0x34
    OptionalInt_00000001400A9920 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400A9920 tValidator;           // +0xC8
};

// 0x00000001417193F0
extern const char g_00000001417193F0[];

// 0x00000001400A9920
Setting_00000001400A9920* sub_00000001400A9920()
{
    static Setting_00000001400A9920 s_tSetting("GreetingsSubtitles", Function_00000001400A9920(g_00000001417193F0));
    return &s_tSetting;
}
