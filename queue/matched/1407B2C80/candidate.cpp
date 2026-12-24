// iblis: std:c++17
struct Callable_00000001407B2C80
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
struct Function_00000001407B2C80
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long anStorage[3];
    explicit Function_00000001407B2C80(const void* pVtbl) { nWord = (unsigned long long)pVtbl; }
    Function_00000001407B2C80(const void* pVtbl, unsigned long long nCaptured)
    {
        nCapture = nCaptured;
        nWord = (unsigned long long)pVtbl;
    }
    Function_00000001407B2C80(Function_00000001407B2C80&& tOther)
    {
        nWord = tOther.nWord;
        nCapture = tOther.nCapture;
        tOther.nWord = 0;
    }
    Function_00000001407B2C80& operator=(Function_00000001407B2C80&& tOther);   // 0x00000001407659D0
    ~Function_00000001407B2C80()
    {
        Callable_00000001407B2C80* pTarget = (nWord & 1) ? (Callable_00000001407B2C80*)(nWord & ~1ull) : (Callable_00000001407B2C80*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct OptionalInt_00000001407B2C80
{
    int nValue;
    bool bHasValue;
    OptionalInt_00000001407B2C80& operator=(int n)
    {
        int& nSlot = nValue;
        bool& bHas = bHasValue;
        nSlot = n;
        if (!bHas)
            bHas = true;
        return *this;
    }
};

struct Range_00000001407B2C80
{
    int anBounds[2];   // minimum, maximum
};

struct Setting_00000001407B2C80
{
    char pad00[0x30];
    int nFlags;                       // +0x30
    OptionalInt_00000001407B2C80 tMin;              // +0x34
    OptionalInt_00000001407B2C80 tMax;              // +0x3C
    char pad44[0xC8 - 0x44];
    Function_00000001407B2C80 tValidator;           // +0xC8
};

extern void* g_000000014166B7E8[];   // 0x000000014166B7E8

// Sets the setting's range and installs a validator for it.
// 0x00000001407B2C80
void sub_00000001407B2C80(Setting_00000001407B2C80* pThis, int nMin, int nMax)
{
    pThis->tMin = nMin;
    pThis->tMax = nMax;
    Range_00000001407B2C80 tRange = { { nMin, nMax } };
    pThis->tValidator = Function_00000001407B2C80(g_000000014166B7E8, *(unsigned long long*)&tRange);
}
