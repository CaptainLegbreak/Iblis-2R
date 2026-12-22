#include <new>

// iblis: std:c++17
// The "AutoMap Party Names" setting (its own setting class): built on first use, then its apply callback and flags set on
// every call.
struct Callable_00000001401701D0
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
struct Function_00000001401701D0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_00000001401701D0(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001401701D0(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001401701D0(Function_00000001401701D0&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001401701D0& operator=(Function_00000001401701D0&& tOther);   // 0x00000001407D6AF0
    ~Function_00000001401701D0()
    {
        Callable_00000001401701D0* pTarget = (nWord & 1) ? (Callable_00000001401701D0*)(nWord & ~1ull) : (Callable_00000001401701D0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};


// A second callable kind, move-constructed in place (0x1400781C0) when assigned.
struct Callable2_00000001401701D0
{
    virtual void Destroy(bool bFree) = 0;
};
struct Function2_00000001401701D0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    Function2_00000001401701D0(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function2_00000001401701D0(Function2_00000001401701D0&& tOther);   // 0x00000001400781C0
    ~Function2_00000001401701D0()
    {
        Callable2_00000001401701D0* pTarget = (nWord & 1) ? (Callable2_00000001401701D0*)(nWord & ~1ull) : (Callable2_00000001401701D0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    Function2_00000001401701D0& operator=(Function2_00000001401701D0&& tOther)
    {
        this->~Function2_00000001401701D0();
        new (this) Function2_00000001401701D0((Function2_00000001401701D0&&)tOther);
        return *this;
    }
};

struct Setting_00000001400A4060
{
    Setting_00000001400A4060(const char* szName, Function_00000001401701D0 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A4060();   // 0x00000001400A3DB0
    const void* pVtbl;
    char pad08[0x28];
    int nFlags;                       // +0x30
    char pad34[0x140 - 0x34];
    Function2_00000001401701D0 tOnApply;            // +0x140
};

extern void* g_0000000141719FC8[];   // 0x0000000141719FC8
extern const char g_000000014171A5A0[];   // 0x000000014171A5A0
extern void* g_000000014171AC38[];   // 0x000000014171AC38
int sub_00000001400B3680(int nValue);   // 0x00000001400B3680
int sub_00000001400B17B0();   // 0x00000001400B17B0

struct AutoMapCentersSetting_1400A8D60 : Setting_00000001400A4060
{
    AutoMapCentersSetting_1400A8D60()
        : Setting_00000001400A4060("AutoMap Party Names", Function_00000001401701D0(g_0000000141719FC8, (unsigned long long)&sub_00000001400B3680))
    {
        pVtbl = g_000000014171A5A0;
    }
};

// 0x00000001400A8D60
AutoMapCentersSetting_1400A8D60* sub_00000001400A8D60()
{
    static AutoMapCentersSetting_1400A8D60 s_tSetting;
    s_tSetting.tOnApply = Function2_00000001401701D0(g_000000014171AC38, (unsigned long long)&sub_00000001400B17B0);
    s_tSetting.nFlags = 1;
    return &s_tSetting;
}
