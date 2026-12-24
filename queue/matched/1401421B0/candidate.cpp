#include <new>

// iblis: std:c++17
// The "VoiceLanguage" setting: built on first use, then on every call its value (the current language from the
// language hook when one is installed, -1 read as 0), its range (0 to 12) and range validator.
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

struct OptionalInt_0000000140141A30
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140141A30& operator=(int n)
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

struct Range_0000000140141A30
{
    int nMin;
    int nMax;
};

struct Setting_0000000140093760
{
    Setting_0000000140093760(const char* szName, Function_0000000140141A30 tOnChange);   // 0x00000001400933B0
    ~Setting_0000000140093760();   // 0x00000001400934B0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140141A30 tMin;              // +0x34
    OptionalInt_0000000140141A30 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140141A30 tValidator;           // +0xC8
    char padF0[0x140 - 0xF0];
    Function2_0000000140141A30 tOnApply;            // +0x140
};

extern void* g_000000014162D4B0[];   // 0x000000014162D4B0
// 0x000000014166B7E8
extern const char g_000000014166B7E8[];
typedef int (*Fn)(int nLanguage);
extern Fn g_0000000141DEF180;   // 0x0000000141DEF180
extern int g_00000001418FA494;   // 0x00000001418FA494

// Passes a language through the hook when one is installed.
inline int ResolveLanguage_1401421B0(int nLanguage)
{
    int nResolved = nLanguage;
    if (g_0000000141DEF180)
        nResolved = g_0000000141DEF180(nLanguage);
    return nResolved;
}

// 0x00000001401421B0
Setting_0000000140093760* sub_00000001401421B0()
{
    static Setting_0000000140093760 s_tSetting("VoiceLanguage", Function_0000000140141A30(g_000000014162D4B0));
    int nLanguage = ResolveLanguage_1401421B0(g_00000001418FA494);
    s_tSetting.nFlags = nLanguage != -1 ? nLanguage : 0;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 12;
    Range_0000000140141A30 tRange = { 0, 12 };
    s_tSetting.tValidator = Function_0000000140141A30(g_000000014166B7E8, *(unsigned long long*)&tRange);
    return &s_tSetting;
}
