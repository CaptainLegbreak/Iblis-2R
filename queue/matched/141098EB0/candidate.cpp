// Constructs a callable around a capture: a value, then an object whose copy constructor copies its first member
// with its own helper and its last member directly.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D2150[];   // 0x00000001416D2150

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Inner_0000000141098EB0
{
    unsigned long long nObject;             // 0x00, copied by its own helper
    char aUnk08[0x28 - 0x08];
    unsigned long long nTail;               // 0x28

    Inner_0000000141098EB0(const Inner_0000000141098EB0& tOther)
        : nObject(1)
    {
        sub_000000014007FF80(&nObject, &tOther.nObject);
        nTail = tOther.nTail;
    }
};

struct Capture_0000000141098EB0
{
    unsigned long long nValue;              // 0x00
    Inner_0000000141098EB0 tInner;          // 0x08
};

struct Callable_0000000141098EB0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    unsigned long long nValue;              // 0x08
    Inner_0000000141098EB0 tInner;          // 0x10

    Callable_0000000141098EB0(const Capture_0000000141098EB0& tCapture);
};

// 0x0000000141098EB0
Callable_0000000141098EB0::Callable_0000000141098EB0(const Capture_0000000141098EB0& tCapture)
    : pVtbl(g_000000014162B7F8), nValue(tCapture.nValue), tInner(tCapture.tInner)
{
    pVtbl = g_00000001416D2150;
}
