// iblis: std:c++17
// The "Lobby Allow Bnet Friends Join" setting: built on first use, then its range (0 to 1) and range validator set on every call.
struct Callable_0000000140CA6520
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
struct Function_0000000140CA6520
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20, n28;
    explicit Function_0000000140CA6520(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140CA6520(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140CA6520(Function_0000000140CA6520&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140CA6520& operator=(Function_0000000140CA6520&& tOther);   // 0x00000001407D6AF0
    ~Function_0000000140CA6520()
    {
        Callable_0000000140CA6520* pTarget = (nWord & 1) ? (Callable_0000000140CA6520*)(nWord & ~1ull) : (Callable_0000000140CA6520*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_0000000140CA6520
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140CA6520& operator=(int n)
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

struct Range_0000000140CA6520
{
    int nMin;
    int nMax;
};

struct Setting_0000000140CA6520
{
    Setting_0000000140CA6520(const char* szName, Function_0000000140CA6520 tOnChange);   // 0x00000001400A3CB0
    ~Setting_0000000140CA6520();   // 0x00000001400A3DB0
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140CA6520 tMin;              // +0x34
    OptionalInt_0000000140CA6520 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140CA6520 tValidator;           // +0xC8
};

// 0x00000001417193F0
extern const char g_00000001417193F0[];
// 0x0000000141758948
extern const char g_0000000141758948[];

// 0x0000000140CA6520
Setting_0000000140CA6520* sub_0000000140CA6520()
{
    static Setting_0000000140CA6520 s_tSetting("Lobby Allow Bnet Friends Join", Function_0000000140CA6520(g_00000001417193F0));
    s_tSetting.nFlags = 1;
    s_tSetting.tMin = 0;
    s_tSetting.tMax = 1;
    Range_0000000140CA6520 tRange = { 0, 1 };
    s_tSetting.tValidator = Function_0000000140CA6520(g_0000000141758948, *(unsigned long long*)&tRange);
    return &s_tSetting;
}
