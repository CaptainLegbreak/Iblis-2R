// Forwards to 0x140FDEA10 with a descriptor built from the source's three fields and a fixed width of 34.
struct Source_0000000140FE11B0
{
    void* pData;
    int nFirst;
    int nSecond;
};

struct Descriptor_0000000140FE10C0
{
    void* pData;
    int nFirst;
    int nSecond;
    int nWidth;
};

int sub_0000000140FDFEE0(void* pTarget, void* pExtra, const Descriptor_0000000140FE10C0* pDescriptor, void* pArg3, void* pArg4);   // 0x0000000140FDFEE0

// 0x0000000140FE11B0
int sub_0000000140FE11B0(const Source_0000000140FE11B0* pSource, void* pTarget, void* pArg3, void* pArg4, void* pExtra)
{
    Descriptor_0000000140FE10C0 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = 34;
    tDescriptor.nSecond = pSource->nSecond;
    return sub_0000000140FDFEE0(pTarget, pExtra, &tDescriptor, pArg3, pArg4);
}
