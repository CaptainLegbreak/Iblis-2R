// iblis: std:c++17
struct Callable_0000000140823DA0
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
struct Function_0000000140823DA0
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long anStorage[3];
    explicit Function_0000000140823DA0(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_0000000140823DA0(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_0000000140823DA0(Function_0000000140823DA0&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_0000000140823DA0& operator=(Function_0000000140823DA0&& tOther);   // 0x00000001407D6AF0
    ~Function_0000000140823DA0()
    {
        Callable_0000000140823DA0* pTarget = (nWord & 1) ? (Callable_0000000140823DA0*)(nWord & ~1ull) : (Callable_0000000140823DA0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_0000000140823DA0
{
    int nValue;
    bool bHasValue;
    OptionalInt_0000000140823DA0& operator=(int n)
    {
        int& nSlot = nValue;
        bool& bHas = bHasValue;
        nSlot = n;
        if (!bHas)
            bHas = true;
        return *this;
    }
};

struct Range_0000000140823DA0
{
    int anBounds[2];   // minimum, maximum
};

struct Setting_0000000140823DA0
{
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_0000000140823DA0 tMin;              // +0x34
    OptionalInt_0000000140823DA0 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_0000000140823DA0 tValidator;           // +0xC8
};

extern void* g_0000000141758948[];   // 0x0000000141758948

// Sets the setting's range and installs a validator for it.
// 0x0000000140823DA0
void sub_0000000140823DA0(Setting_0000000140823DA0* pThis, int nMin, int nMax)
{
    pThis->tMin = nMin;
    pThis->tMax = nMax;
    Range_0000000140823DA0 tRange = { { nMin, nMax } };
    pThis->tValidator = Function_0000000140823DA0(g_0000000141758948, *(unsigned long long*)&tRange);
}
