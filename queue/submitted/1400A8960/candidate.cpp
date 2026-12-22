// iblis: std:c++17
#include <new>
// The "AutoMapFadeAllCustomOpacity" setting: built on first use, then its range (0 to 100) and range validator set on every call.
struct Callable_00000001400A8960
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
struct Function_00000001400A8960
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_00000001400A8960(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400A8960(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400A8960(Function_00000001400A8960&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400A8960& operator=(Function_00000001400A8960&& tOther);   // 0x00000001407D6AF0
    ~Function_00000001400A8960()
    {
        Callable_00000001400A8960* pTarget = (nWord & 1) ? (Callable_00000001400A8960*)(nWord & ~1ull) : (Callable_00000001400A8960*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001400A8960
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400A8960& operator=(int n)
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

struct Range_00000001400A8960
{
    int nMin;
    int nMax;
};

// A second callable kind, move-constructed in place (0x1400781C0) when assigned.
struct Callable2_00000001400A8960
{
    virtual void Destroy(bool bFree) = 0;
};
struct Function2_00000001400A8960
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    Function2_00000001400A8960(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function2_00000001400A8960(Function2_00000001400A8960&& tOther);   // 0x00000001400781C0
    ~Function2_00000001400A8960()
    {
        Callable2_00000001400A8960* pTarget = (nWord & 1) ? (Callable2_00000001400A8960*)(nWord & ~1ull) : (Callable2_00000001400A8960*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    Function2_00000001400A8960& operator=(Function2_00000001400A8960&& tOther)
    {
        this->~Function2_00000001400A8960();
        new (this) Function2_00000001400A8960((Function2_00000001400A8960&&)tOther);
        return *this;
    }
};

struct Setting_00000001400A4060
{
    Setting_00000001400A4060(const char* szName, Function_00000001400A8960 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A4060();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001400A8960 tMin;              // +0x34
    OptionalInt_00000001400A8960 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400A8960 tValidator;           // +0xC8
    char padF8[0x140 - 0xF8];
    Function2_00000001400A8960 tOnApply;            // +0x140
};

// 0x00000001417193F0
extern const char g_00000001417193F0[];
// 0x0000000141758948
extern const char g_0000000141758948[];
extern void* g_000000014171AC38[];   // 0x000000014171AC38
int sub_00000001400B17B0();   // 0x00000001400B17B0

// 0x00000001400A8960
Setting_00000001400A4060* sub_00000001400A8960()
{
    static Setting_00000001400A4060 s_tSetting("AutoMapFadeAllCustomOpacity", Function_00000001400A8960(g_00000001417193F0));
    s_tSetting.tOnApply = Function2_00000001400A8960(g_000000014171AC38, (unsigned long long)&sub_00000001400B17B0);
    s_tSetting.nFlags = 50;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 100;
    Range_00000001400A8960 tRange = { 0, 100 };
    s_tSetting.tValidator = Function_00000001400A8960(g_0000000141758948, *(unsigned long long*)&tRange);
    return &s_tSetting;
}
