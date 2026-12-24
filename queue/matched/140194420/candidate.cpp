// Sets or clears flag 0x10 in the manager's options word: a nonzero argument clears it.

struct Manager
{
    unsigned char pad0[0x5128B8];
    unsigned int nOptions;
};
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

// 0x0000000140194420
void sub_0000000140194420(void* pUnused, int* pValue)
{
    int nValue = *pValue;
    Manager* pManager = ((Manager*)sub_0000000140B8B7B0());
    pManager->nOptions = !nValue ? (pManager->nOptions | 0x10u) : (pManager->nOptions & ~0x10u);
}
