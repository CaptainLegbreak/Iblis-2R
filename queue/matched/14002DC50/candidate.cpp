// iblis: std:c++17
// The "Graphics Mode" setting: built on first use, then its range (0 to 1) and range validator set on every call.
struct Callable_00000001400990D0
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
struct Function_00000001400990D0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_00000001400990D0(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001400990D0(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001400990D0(Function_00000001400990D0&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001400990D0& operator=(Function_00000001400990D0&& tOther);   // 0x00000001407659D0
    ~Function_00000001400990D0()
    {
        Callable_00000001400990D0* pTarget = (nWord & 1) ? (Callable_00000001400990D0*)(nWord & ~1ull) : (Callable_00000001400990D0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001400990D0
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001400990D0& operator=(int n)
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

struct Range_00000001400990D0
{
    int nMin;
    int nMax;
};

struct Setting_0000000140093760
{
    Setting_0000000140093760(const char* szName, Function_00000001400990D0 tOnChange);   // 0x00000001400933B0
    ~Setting_0000000140093760();   // 0x00000001400934B0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001400990D0 tMin;              // +0x34
    OptionalInt_00000001400990D0 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001400990D0 tValidator;           // +0xC8
};

// 0x000000014162D4B0
extern const char g_000000014162EB50[];
// 0x000000014166B7E8
extern const char g_000000014166B7E8[];

struct String_1407B2BF0;
String_1407B2BF0* sub_00000001407B2BF0();   // 0x00000001407B2BF0
struct Element_140096DD0;
struct GrowArray_140096DD0;
Element_140096DD0* sub_0000000140096DD0(GrowArray_140096DD0* pArray, const Element_140096DD0* pValue);   // 0x0000000140096DD0

inline Setting_0000000140093760& GetGraphicsMode()
{
    static Setting_0000000140093760 s_tSetting("Graphics Mode", Function_00000001400990D0(g_000000014162EB50));
    s_tSetting.nFlags = 0;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 1;
    Range_00000001400990D0 tRange = { 0, 1 };
    s_tSetting.tValidator = Function_00000001400990D0(g_000000014166B7E8, *(unsigned long long*)&tRange);
    return s_tSetting;
}

// Adds the setting to the registry's list.
// 0x000000014002DC50
void sub_000000014002DC50()
{
    GrowArray_140096DD0* pSettings = reinterpret_cast<GrowArray_140096DD0*>(sub_00000001407B2BF0());
    Setting_0000000140093760* pSetting = &GetGraphicsMode();
    sub_0000000140096DD0(pSettings, reinterpret_cast<const Element_140096DD0*>(&pSetting));
}
