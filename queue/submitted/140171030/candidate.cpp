// iblis: std:c++17
// The "TTS Speed" setting: built on first use, then its range (0 to 100) and range validator set on every call.
struct Callable_0000000140171030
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
struct Function_0000000140171030
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_0000000140171030(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140171030(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140171030(Function_0000000140171030&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140171030& operator=(Function_0000000140171030&& tOther);   // 0x00000001407D6AF0
    ~Function_0000000140171030()
    {
        Callable_0000000140171030* pTarget = (nWord & 1) ? (Callable_0000000140171030*)(nWord & ~1ull) : (Callable_0000000140171030*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

inline void* operator new(unsigned long long, void* pPlace) { return pPlace; }

// A second callable kind, move-constructed in place (0x1400781C0) when assigned.
struct Callable2_0000000140171030
{
    virtual void Destroy(bool bFree) = 0;
};
struct Function2_0000000140171030
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    Function2_0000000140171030(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function2_0000000140171030(Function2_0000000140171030&& tOther);   // 0x00000001400781C0
    ~Function2_0000000140171030()
    {
        Callable2_0000000140171030* pTarget = (nWord & 1) ? (Callable2_0000000140171030*)(nWord & ~1ull) : (Callable2_0000000140171030*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    Function2_0000000140171030& operator=(Function2_0000000140171030&& tOther)
    {
        this->~Function2_0000000140171030();
        new (this) Function2_0000000140171030((Function2_0000000140171030&&)tOther);
        return *this;
    }
};

struct OptionalInt_0000000140171030
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140171030& operator=(int n)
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

struct Range_0000000140171030
{
    int nMin;
    int nMax;
};

struct Setting_0000000140171030
{
    Setting_0000000140171030(const char* szName, Function_0000000140171030 tOnChange);   // 0x00000001400A3CB0
    ~Setting_0000000140171030();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140171030 tMin;              // +0x34
    OptionalInt_0000000140171030 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140171030 tValidator;           // +0xC8
    char padF8[0x140 - 0xF8];
    Function2_0000000140171030 tOnApply;            // +0x140
};

// 0x00000001417193F0
extern const char g_00000001417193F0[];
// 0x0000000141758948
extern const char g_0000000141758948[];
int sub_00000001401AD8E0();   // 0x00000001401AD8E0
// 0x000000014171A3E8
extern const char g_000000014171A3E8[];

// 0x0000000140171030
Setting_0000000140171030* sub_0000000140171030()
{
    static Setting_0000000140171030 s_tSetting("TTS Speed", Function_0000000140171030(g_00000001417193F0));
    s_tSetting.nFlags = 50;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 100;
    Range_0000000140171030 tRange = { 0, 100 };
    s_tSetting.tValidator = Function_0000000140171030(g_0000000141758948, *(unsigned long long*)&tRange);
    s_tSetting.tOnApply = Function2_0000000140171030(g_000000014171A3E8, (unsigned long long)&sub_00000001401AD8E0);
    return &s_tSetting;
}
