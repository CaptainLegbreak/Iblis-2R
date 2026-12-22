// iblis: std:c++17
// The "Graphics Mode" setting: built on first use, then its range (0 to 1) and range validator set on every call.
struct Callable_00000001400A9CA0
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
struct Function_00000001400A9CA0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_00000001400A9CA0(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400A9CA0(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400A9CA0(Function_00000001400A9CA0&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400A9CA0& operator=(Function_00000001400A9CA0&& tOther);   // 0x00000001407D6AF0
    ~Function_00000001400A9CA0()
    {
        Callable_00000001400A9CA0* pTarget = (nWord & 1) ? (Callable_00000001400A9CA0*)(nWord & ~1ull) : (Callable_00000001400A9CA0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001400A9CA0
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400A9CA0& operator=(int n)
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

struct Range_00000001400A9CA0
{
    int nMin;
    int nMax;
};

struct Setting_00000001400A4060
{
    Setting_00000001400A4060(const char* szName, Function_00000001400A9CA0 tOnChange);   // 0x00000001400A3CB0
    ~Setting_00000001400A4060();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001400A9CA0 tMin;              // +0x34
    OptionalInt_00000001400A9CA0 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400A9CA0 tValidator;           // +0xC8
};

// 0x00000001417193F0
extern const char g_000000014171AAE8[];
// 0x0000000141758948
extern const char g_0000000141758948[];

struct String_140823D10;
String_140823D10* sub_0000000140823D10();   // 0x0000000140823D10
struct Element_1400A77F0;
struct GrowArray_1400A77F0;
Element_1400A77F0* sub_00000001400A77F0(GrowArray_1400A77F0* pArray, const Element_1400A77F0* pValue);   // 0x00000001400A77F0

inline Setting_00000001400A4060& GetGraphicsMode()
{
    static Setting_00000001400A4060 s_tSetting("Graphics Mode", Function_00000001400A9CA0(g_000000014171AAE8));
    s_tSetting.nFlags = 0;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 1;
    Range_00000001400A9CA0 tRange = { 0, 1 };
    s_tSetting.tValidator = Function_00000001400A9CA0(g_0000000141758948, *(unsigned long long*)&tRange);
    return s_tSetting;
}

// Adds the setting to the registry's list.
// 0x000000014002DDD0
void sub_000000014002DDD0()
{
    GrowArray_1400A77F0* pSettings = reinterpret_cast<GrowArray_1400A77F0*>(sub_0000000140823D10());
    Setting_00000001400A4060* pSetting = &GetGraphicsMode();
    sub_00000001400A77F0(pSettings, reinterpret_cast<const Element_1400A77F0*>(&pSetting));
}
