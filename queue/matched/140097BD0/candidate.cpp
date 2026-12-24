// iblis: std:c++17
#include <new>
// The "AutoMapFade" setting: built on first use, then its range (0 to 3) and range validator set on every call.
struct Callable_0000000140097BD0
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
struct Function_0000000140097BD0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_0000000140097BD0(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140097BD0(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140097BD0(Function_0000000140097BD0&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140097BD0& operator=(Function_0000000140097BD0&& tOther);   // 0x00000001407659D0
    ~Function_0000000140097BD0()
    {
        Callable_0000000140097BD0* pTarget = (nWord & 1) ? (Callable_0000000140097BD0*)(nWord & ~1ull) : (Callable_0000000140097BD0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_0000000140097BD0
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140097BD0& operator=(int n)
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

struct Range_0000000140097BD0
{
    int nMin;
    int nMax;
};

// A second callable kind, move-constructed in place (0x14006E5A0) when assigned.
struct Callable2_0000000140097BD0
{
    virtual void Destroy(bool bFree) = 0;
};
struct Function2_0000000140097BD0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    Function2_0000000140097BD0(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function2_0000000140097BD0(Function2_0000000140097BD0&& tOther);   // 0x000000014006E5A0
    ~Function2_0000000140097BD0()
    {
        Callable2_0000000140097BD0* pTarget = (nWord & 1) ? (Callable2_0000000140097BD0*)(nWord & ~1ull) : (Callable2_0000000140097BD0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    Function2_0000000140097BD0& operator=(Function2_0000000140097BD0&& tOther)
    {
        this->~Function2_0000000140097BD0();
        new (this) Function2_0000000140097BD0((Function2_0000000140097BD0&&)tOther);
        return *this;
    }
};

struct Setting_0000000140093760
{
    Setting_0000000140093760(const char* szName, Function_0000000140097BD0 tOnChange);   // 0x00000001400933B0
    ~Setting_0000000140093760();   // 0x00000001400934B0
    const void* pVtbl;                // +0x00
    char pad08[0x28];
    int nFlags;                       // +0x30
    OptionalInt_0000000140097BD0 tMin;              // +0x34
    OptionalInt_0000000140097BD0 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140097BD0 tValidator;           // +0xC8
    char padF8[0x140 - 0xF8];
    Function2_0000000140097BD0 tOnApply;            // +0x140
};

int sub_00000001400A1410(int nValue);   // 0x00000001400A1410
// 0x000000014162DCA0
extern const char g_000000014162DCA0[];
// 0x000000014162E248
extern const char g_000000014162E248[];
// 0x000000014166B7E8
extern const char g_000000014166B7E8[];
extern void* g_000000014162ECA0[];   // 0x000000014162ECA0
int sub_00000001400A0860();   // 0x00000001400A0860

struct AutoMapFadeSetting_140097BD0 : Setting_0000000140093760
{
    AutoMapFadeSetting_140097BD0() : Setting_0000000140093760("AutoMapFade", Function_0000000140097BD0(g_000000014162DCA0, (unsigned long long)sub_00000001400A1410))
    {
        pVtbl = g_000000014162E248;
    }
};

// 0x0000000140097BD0
Setting_0000000140093760* sub_0000000140097BD0()
{
    static AutoMapFadeSetting_140097BD0 s_tSetting;
    s_tSetting.tOnApply = Function2_0000000140097BD0(g_000000014162ECA0, (unsigned long long)&sub_00000001400A0860);
    s_tSetting.nFlags = 0;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 3;
    Range_0000000140097BD0 tRange = { 0, 3 };
    s_tSetting.tValidator = Function_0000000140097BD0(g_000000014166B7E8, *(unsigned long long*)&tRange);
    return &s_tSetting;
}
