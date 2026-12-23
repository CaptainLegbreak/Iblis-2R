// Constructs a callable around a capture: a value, then an object whose copy constructor copies its first member
// with its own helper and its last member directly.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BF7C0[];   // 0x00000001417BF7C0

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Inner_000000014111D5E0
{
    unsigned long long nObject;             // 0x00, copied by its own helper
    char aUnk08[0x28 - 0x08];
    unsigned long long nTail;               // 0x28

    Inner_000000014111D5E0(const Inner_000000014111D5E0& tOther)
        : nObject(1)
    {
        sub_000000014008F8C0(&nObject, &tOther.nObject);
        nTail = tOther.nTail;
    }
};

struct Capture_000000014111D5E0
{
    unsigned long long nValue;              // 0x00
    Inner_000000014111D5E0 tInner;          // 0x08
};

struct Callable_000000014111D5E0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    unsigned long long nValue;              // 0x08
    Inner_000000014111D5E0 tInner;          // 0x10

    Callable_000000014111D5E0(const Capture_000000014111D5E0& tCapture);
};

// 0x000000014111D5E0
Callable_000000014111D5E0::Callable_000000014111D5E0(const Capture_000000014111D5E0& tCapture)
    : pVtbl(g_0000000141717548), nValue(tCapture.nValue), tInner(tCapture.tInner)
{
    pVtbl = g_00000001417BF7C0;
}
