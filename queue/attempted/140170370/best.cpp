// iblis: std:c++17
// The "Music Volume" setting: built on first use, then its range (0 to 100) and range validator set on every call.
struct Callable_0000000140170370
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
struct Function_0000000140170370
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_0000000140170370(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140170370(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140170370(Function_0000000140170370&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140170370& operator=(Function_0000000140170370&& tOther);   // 0x00000001407D6AF0
    ~Function_0000000140170370()
    {
        Callable_0000000140170370* pTarget = (nWord & 1) ? (Callable_0000000140170370*)(nWord & ~1ull) : (Callable_0000000140170370*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

inline void* operator new(unsigned long long, void* pPlace) { return pPlace; }

// A second callable kind, move-constructed in place (0x1400781C0) when assigned.
struct Callable2_0000000140170370
{
    virtual void Destroy(bool bFree) = 0;
};
struct Function2_0000000140170370
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    Function2_0000000140170370(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function2_0000000140170370(Function2_0000000140170370&& tOther);   // 0x00000001400781C0
    ~Function2_0000000140170370()
    {
        Callable2_0000000140170370* pTarget = (nWord & 1) ? (Callable2_0000000140170370*)(nWord & ~1ull) : (Callable2_0000000140170370*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    Function2_0000000140170370& operator=(Function2_0000000140170370&& tOther)
    {
        this->~Function2_0000000140170370();
        new (this) Function2_0000000140170370((Function2_0000000140170370&&)tOther);
        return *this;
    }
};

struct OptionalInt_0000000140170370
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140170370& operator=(int n)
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

struct Range_0000000140170370
{
    int nMin;
    int nMax;
};

struct Setting_0000000140170370
{
    Setting_0000000140170370(const char* szName, Function_0000000140170370 tOnChange);   // 0x00000001400A3CB0
    ~Setting_0000000140170370();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140170370 tMin;              // +0x34
    OptionalInt_0000000140170370 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140170370 tValidator;           // +0xC8
    char padF8[0x140 - 0xF8];
    Function2_0000000140170370 tOnApply;            // +0x140
};

// 0x000000014171D6A8
extern const char g_000000014171D6A8[];
// 0x0000000141758948
extern const char g_0000000141758948[];
int sub_00000001401AD8E0();   // 0x00000001401AD8E0
// 0x000000014171A3E8
extern const char g_000000014171A3E8[];

// 0x0000000140170370
Setting_0000000140170370* sub_0000000140170370()
{
    static Setting_0000000140170370 s_tSetting("Music Volume", Function_0000000140170370(g_000000014171D6A8));
    s_tSetting.nFlags = 100;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 100;
    Range_0000000140170370 tRange = { 0, 100 };
    s_tSetting.tValidator = Function_0000000140170370(g_0000000141758948, *(unsigned long long*)&tRange);
    s_tSetting.tOnApply = Function2_0000000140170370(g_000000014171A3E8, (unsigned long long)&sub_00000001401AD8E0);
    return &s_tSetting;
}
