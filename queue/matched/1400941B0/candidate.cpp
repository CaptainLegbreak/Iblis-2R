#include <new>

// iblis: std:c++17
// The "Game Resolution" setting (its own setting class): built on first use, then its apply callback, value and validator set on
// every call.
struct Callable_0000000140141A30
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_0000000140141A30
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_0000000140141A30(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140141A30(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140141A30(Function_0000000140141A30&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140141A30& operator=(Function_0000000140141A30&& tOther);   // 0x00000001407659D0
    ~Function_0000000140141A30()
    {
        Callable_0000000140141A30* pTarget = (nWord & 1) ? (Callable_0000000140141A30*)(nWord & ~1ull) : (Callable_0000000140141A30*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};


// A second callable kind, move-constructed in place (0x14006E5A0) when assigned.
struct Callable2_0000000140141A30
{
    virtual void Destroy(bool bFree) = 0;
};
struct Function2_0000000140141A30
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function2_0000000140141A30(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function2_0000000140141A30(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function2_0000000140141A30(Function2_0000000140141A30&& tOther);   // 0x000000014006E5A0
    ~Function2_0000000140141A30()
    {
        Callable2_0000000140141A30* pTarget = (nWord & 1) ? (Callable2_0000000140141A30*)(nWord & ~1ull) : (Callable2_0000000140141A30*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    Function2_0000000140141A30& operator=(Function2_0000000140141A30&& tOther)
    {
        this->~Function2_0000000140141A30();
        new (this) Function2_0000000140141A30((Function2_0000000140141A30&&)tOther);
        return *this;
    }
};

struct Setting_0000000140093760
{
    Setting_0000000140093760(const char* szName, Function_0000000140141A30 tOnChange);   // 0x00000001400933B0
    ~Setting_0000000140093760();   // 0x00000001400934B0
    const void* pVtbl;
    char pad08[0x28];
    int nFlags;                       // +0x30
    char pad34[0xC8 - 0x34];
    Function_0000000140141A30 tValidator;           // +0xC8
    char padF0[0x140 - 0xF0];
    Function2_0000000140141A30 tOnApply;            // +0x140
};

extern void* g_000000014162DCA0[];   // 0x000000014162DCA0
extern const char g_000000014162E248[];   // 0x000000014162E248
int sub_0000000140060900();   // 0x0000000140060900
extern void* g_000000014162DBB0[];   // 0x000000014162DBB0
extern void* g_000000014162DF10[];   // 0x000000014162DF10

struct GameResolutionSetting_1400941B0 : Setting_0000000140093760
{
    GameResolutionSetting_1400941B0()
        : Setting_0000000140093760("Game Resolution", Function_0000000140141A30(g_000000014162DCA0, (unsigned long long)&sub_0000000140060900))
    {
        pVtbl = g_000000014162E248;
    }
};

// 0x00000001400941B0
GameResolutionSetting_1400941B0* sub_00000001400941B0()
{
    static GameResolutionSetting_1400941B0 s_tSetting;
    s_tSetting.tOnApply = Function2_0000000140141A30(g_000000014162DBB0);
    s_tSetting.nFlags = 1;
    s_tSetting.tValidator = Function_0000000140141A30(g_000000014162DF10);
    return &s_tSetting;
}
