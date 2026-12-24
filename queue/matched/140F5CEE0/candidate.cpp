// Forwards to 0x140F5A740 with a descriptor built from the source's three fields and a fixed width of 34.
struct Source_0000000140F5CEE0
{
    void* pData;
    int nFirst;
    int nSecond;
};

struct Descriptor_0000000140F5CDF0
{
    void* pData;
    int nFirst;
    int nSecond;
    int nWidth;
};

int sub_0000000140F5BC10(void* pTarget, void* pExtra, const Descriptor_0000000140F5CDF0* pDescriptor, void* pArg3, void* pArg4);   // 0x0000000140F5BC10

// 0x0000000140F5CEE0
int sub_0000000140F5CEE0(const Source_0000000140F5CEE0* pSource, void* pTarget, void* pArg3, void* pArg4, void* pExtra)
{
    Descriptor_0000000140F5CDF0 tDescriptor;
    tDescriptor.pData = pSource->pData;
    tDescriptor.nFirst = pSource->nFirst;
    tDescriptor.nWidth = 34;
    tDescriptor.nSecond = pSource->nSecond;
    return sub_0000000140F5BC10(pTarget, pExtra, &tDescriptor, pArg3, pArg4);
}
