// iblis: std:c++17
// The "Confine Cursor" setting, built on first use.
struct Callable_00000001400A5720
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
struct Function_00000001400A5720
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_00000001400A5720(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400A5720(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400A5720(Function_00000001400A5720&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400A5720& operator=(Function_00000001400A5720&& tOther);   // 0x00000001407D6AF0
    ~Function_00000001400A5720()
    {
        Callable_00000001400A5720* pTarget = (nWord & 1) ? (Callable_00000001400A5720*)(nWord & ~1ull) : (Callable_00000001400A5720*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001400A5720
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400A5720& operator=(int n)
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

struct Range_00000001400A5720
{
    int nMin;
    int nMax;
};

struct Setting_00000001400A5720
{
    Setting_00000001400A5720(const char* szName, Function_00000001400A5720 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A5720();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001400A5720 tMin;              // +0x34
    OptionalInt_00000001400A5720 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400A5720 tValidator;           // +0xC8
};

// 0x0000000141719F98
extern const char g_0000000141719F98[];

// 0x00000001400A5720
Setting_00000001400A5720* sub_00000001400A5720()
{
    static Setting_00000001400A5720 s_tSetting("Confine Cursor", Function_00000001400A5720(g_0000000141719F98));
    return &s_tSetting;
}
