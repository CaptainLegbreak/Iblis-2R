// Not original: the _ReadWriteBarrier() call makes no instructions; it keeps the flag's load ahead of the others.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct Unk141329080Owner
{
    char unk0x00[0x178];
    unsigned long long n178;                // 0x178
    unsigned long long n180;                // 0x180
};

struct Unk141329080
{
    char unk0x00[0x08];
    Unk141329080Owner* volatile pOwner;     // 0x08
};

struct OutStream_140326880;
OutStream_140326880* sub_0000000140326880(OutStream_140326880* pOut, unsigned long long nValue);   // 0x0000000140326880

// Writes one of the owner's two numbers, the one the flag chooses, to the output stream.
// 0x0000000141329080
void sub_0000000141329080(Unk141329080* pThis, OutStream_140326880* pOut, void* pUnused, const bool* pAlternate)
{
    const bool bAlternate = *pAlternate;
    _ReadWriteBarrier();
    unsigned long long nValue = pThis->pOwner->n180;
    if (bAlternate)
        nValue = pThis->pOwner->n178;
    sub_0000000140326880(pOut, nValue);
}
