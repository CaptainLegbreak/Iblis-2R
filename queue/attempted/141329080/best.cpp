struct Unk141329080Owner
{
    char unk0x00[0x178];
    void* p178;                             // 0x178
    void* p180;                             // 0x180
};

struct Unk141329080
{
    char unk0x00[0x08];
    Unk141329080Owner* volatile pOwner;     // 0x08
};

void sub_0000000140326880(void* a, void* b); // 0x0000000140326880

// 0x0000000141329080
void sub_0000000141329080(Unk141329080* pThis, void* pOut, void* pUnused, const bool* pAlternate)
{
    const bool bAlternate = *pAlternate;
    void* p = pThis->pOwner->p180;
    if (bAlternate)
        p = pThis->pOwner->p178;
    sub_0000000140326880(pOut, p);
}
