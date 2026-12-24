// Not original: the _ReadWriteBarrier() call makes no instructions; it keeps the flag's load ahead of the others.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct Unk1412A2AD0Owner
{
    char unk0x00[0x178];
    unsigned long long n178;                // 0x178
    unsigned long long n180;                // 0x180
};

struct Unk1412A2AD0
{
    char unk0x00[0x08];
    Unk1412A2AD0Owner* volatile pOwner;     // 0x08
};

struct OutStream_1402DD390;
OutStream_1402DD390* sub_00000001402DD390(OutStream_1402DD390* pOut, unsigned long long nValue);   // 0x00000001402DD390

// Writes one of the owner's two numbers, the one the flag chooses, to the output stream.
// 0x00000001412A2AD0
void sub_00000001412A2AD0(Unk1412A2AD0* pThis, OutStream_1402DD390* pOut, void* pUnused, const bool* pAlternate)
{
    const bool bAlternate = *pAlternate;
    _ReadWriteBarrier();
    unsigned long long nValue = pThis->pOwner->n180;
    if (bAlternate)
        nValue = pThis->pOwner->n178;
    sub_00000001402DD390(pOut, nValue);
}
