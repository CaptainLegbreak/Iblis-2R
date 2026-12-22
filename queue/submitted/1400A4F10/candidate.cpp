#include <new>

// iblis: std:c++17
// The "Perspective" setting: built on first use, then its apply callback set on every call.
struct Callable_00000001400A4F10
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
struct Function_00000001400A4F10
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_00000001400A4F10(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400A4F10(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400A4F10(Function_00000001400A4F10&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400A4F10& operator=(Function_00000001400A4F10&& tOther);   // 0x00000001407D6AF0
    ~Function_00000001400A4F10()
    {
        Callable_00000001400A4F10* pTarget = (nWord & 1) ? (Callable_00000001400A4F10*)(nWord & ~1ull) : (Callable_00000001400A4F10*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};


// A second callable kind, move-constructed in place (0x1400781C0) when assigned.
struct Callable2_00000001400A4F10
{
    virtual void Destroy(bool bFree) = 0;
};
struct Function2_00000001400A4F10
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    Function2_00000001400A4F10(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function2_00000001400A4F10(Function2_00000001400A4F10&& tOther);   // 0x00000001400781C0
    ~Function2_00000001400A4F10()
    {
        Callable2_00000001400A4F10* pTarget = (nWord & 1) ? (Callable2_00000001400A4F10*)(nWord & ~1ull) : (Callable2_00000001400A4F10*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    Function2_00000001400A4F10& operator=(Function2_00000001400A4F10&& tOther)
    {
        this->~Function2_00000001400A4F10();
        new (this) Function2_00000001400A4F10((Function2_00000001400A4F10&&)tOther);
        return *this;
    }
};

struct OptionalInt_00000001400A4F10
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400A4F10& operator=(int n)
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

struct Setting_00000001400A4060
{
    Setting_00000001400A4060(const char* szName, Function_00000001400A4F10 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A4060();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001400A4F10 tMin;              // +0x34
    OptionalInt_00000001400A4F10 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400A4F10 tValidator;           // +0xC8
    char padF0[0x140 - 0xF0];
    Function2_00000001400A4F10 tOnApply;            // +0x140
};

// 0x000000014171A1A8
extern const char g_000000014171A1A8[];
int sub_00000001406CD310();   // 0x00000001406CD310
// 0x000000014171A3E8
extern const char g_000000014171A3E8[];

// 0x00000001400A4F10
Setting_00000001400A4060* sub_00000001400A4F10()
{
    static Setting_00000001400A4060 s_tSetting("Perspective", Function_00000001400A4F10(g_000000014171A1A8));
    s_tSetting.tOnApply = Function2_00000001400A4F10(g_000000014171A3E8, (unsigned long long)&sub_00000001406CD310);
    return &s_tSetting;
}
