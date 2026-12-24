// iblis: std:c++17
// The "Chat Font Size" setting: built on first use, then its range (0 to 3) and range validator set on every call.
struct Callable_0000000140098620
{
    virtual void Destroy(bool bFree) = 0;
    virtual int Invoke(const int& nValue) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_0000000140098620
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    explicit Function_0000000140098620(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140098620(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140098620(Function_0000000140098620&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140098620& operator=(Function_0000000140098620&& tOther);   // 0x00000001407659D0
    int operator()(int nValue)
    {
        Callable_0000000140098620* pTarget = (nWord & 1) ? (Callable_0000000140098620*)(nWord & ~1ull) : (Callable_0000000140098620*)this;
        return pTarget->Invoke(nValue);
    }
    ~Function_0000000140098620()
    {
        Callable_0000000140098620* pTarget = (nWord & 1) ? (Callable_0000000140098620*)(nWord & ~1ull) : (Callable_0000000140098620*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_0000000140098620
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140098620& operator=(int n)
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

struct Range_0000000140098620
{
    int nMin;
    int nMax;
};

struct Setting_0000000140093760
{
    Setting_0000000140093760(const char* szName, Function_0000000140098620 tOnChange);   // 0x00000001400933B0
    ~Setting_0000000140093760();   // 0x00000001400934B0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140098620 tMin;              // +0x34
    OptionalInt_0000000140098620 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140098620 tValidator;           // +0xC8
    char padF0[0x118 - 0xF0];
    Function_0000000140098620 tIsValid;             // +0x118
};

// 0x000000014162D4B0
extern const char g_000000014162D4B0[];
// 0x000000014166B7E8
extern const char g_000000014166B7E8[];

// 0x0000000140098620
Setting_0000000140093760* sub_0000000140098620()
{
    static Setting_0000000140093760 s_tSetting("Chat Font Size", Function_0000000140098620(g_000000014162D4B0));
    bool bValid = s_tSetting.tIsValid(s_tSetting.tValidator(s_tSetting.nFlags)) != 0;
    int nSize = s_tSetting.nFlags;
    if (!bValid)
        nSize = 1;
    s_tSetting.nFlags = nSize;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 3;
    Range_0000000140098620 tRange = { 0, 3 };
    s_tSetting.tValidator = Function_0000000140098620(g_000000014166B7E8, *(unsigned long long*)&tRange);
    return &s_tSetting;
}
