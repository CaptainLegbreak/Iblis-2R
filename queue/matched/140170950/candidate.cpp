#include <new>

// iblis: std:c++17
// The "VoiceLanguage" setting: built on first use, then on every call its value (the current language from the
// language hook when one is installed, -1 read as 0), its range (0 to 12) and range validator.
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

struct OptionalInt_00000001401701D0
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001401701D0& operator=(int n)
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

struct Range_00000001401701D0
{
    int nMin;
    int nMax;
};

struct Setting_00000001400A4060
{
    Setting_00000001400A4060(const char* szName, Function_00000001401701D0 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A4060();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001401701D0 tMin;              // +0x34
    OptionalInt_00000001401701D0 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001401701D0 tValidator;           // +0xC8
    char padF0[0x140 - 0xF0];
    Function2_00000001401701D0 tOnApply;            // +0x140
};

extern void* g_00000001417193F0[];   // 0x00000001417193F0
// 0x0000000141758948
extern const char g_0000000141758948[];
typedef int (*LanguageHook_140170950)(int nLanguage);
extern LanguageHook_140170950 g_0000000141EDE3E8;   // 0x0000000141EDE3E8
// iblis: differs the hook is called here with a language id and returns one
extern int g_00000001419E8F44;   // 0x00000001419E8F44

// Passes a language through the hook when one is installed.
inline int ResolveLanguage_140170950(int nLanguage)
{
    int nResolved = nLanguage;
    if (g_0000000141EDE3E8)
        nResolved = g_0000000141EDE3E8(nLanguage);
    return nResolved;
}

// 0x0000000140170950
Setting_00000001400A4060* sub_0000000140170950()
{
    static Setting_00000001400A4060 s_tSetting("VoiceLanguage", Function_00000001401701D0(g_00000001417193F0));
    int nLanguage = ResolveLanguage_140170950(g_00000001419E8F44);
    s_tSetting.nFlags = nLanguage != -1 ? nLanguage : 0;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 12;
    Range_00000001401701D0 tRange = { 0, 12 };
    s_tSetting.tValidator = Function_00000001401701D0(g_0000000141758948, *(unsigned long long*)&tRange);
    return &s_tSetting;
}
