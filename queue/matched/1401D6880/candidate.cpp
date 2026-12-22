// Sets or clears flag 0x10 in the manager's options word: a nonzero argument clears it.

struct Manager
{
    unsigned char pad0[0x512B68];
    unsigned int nOptions;
};
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

// 0x00000001401D6880
void sub_00000001401D6880(void* pUnused, int* pValue)
{
    int nValue = *pValue;
    Manager* pManager = ((Manager*)sub_0000000140C062C0());
    pManager->nOptions = !nValue ? (pManager->nOptions | 0x10u) : (pManager->nOptions & ~0x10u);
}
