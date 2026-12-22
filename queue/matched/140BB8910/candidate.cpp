// Fills a CPU information block from CPUID: the vendor and highest standard leaf, leaves 1 and 4, the highest
// extended leaf, leaf 0x80000001's ecx/edx, the brand string and leaf 0x80000008's ecx. Returns 0 when CPUID
// reports no standard leaves, 1 when there are no extended leaves and 2 otherwise.
#include <intrin.h>
#include <string.h>

struct CpuInfo_140BB8910
{
    unsigned int nMaxLeaf;                  // 0x00
    int aVendor[3];                         // 0x04: ebx, edx, ecx of leaf 0
    char unk0x10[0x04];
    int aLeaf1[4];                          // 0x14
    int aLeaf4[4];                          // 0x24
    unsigned int nMaxExtendedLeaf;          // 0x34
    int aExtended1[2];                      // 0x38: ecx, edx of leaf 0x80000001
    int aBrand[12];                         // 0x40: leaves 0x80000002-0x80000004
    char unk0x70[0x04];
    int nExtended8Ecx;                      // 0x74
};

// 0x0000000140BB8910
int sub_0000000140BB8910(CpuInfo_140BB8910* pInfo)
{
    memset(pInfo, 0, sizeof(*pInfo));
    int aRegs[4];
    __cpuid(aRegs, 0);
    struct { unsigned int v; } nMaxLeafHeld;   // non-original: a one-member struct decides the register
    nMaxLeafHeld.v = aRegs[0];
    if (!nMaxLeafHeld.v)
        return 0;
    pInfo->aVendor[2] = aRegs[2];
    pInfo->aVendor[0] = aRegs[1];
    pInfo->aVendor[1] = aRegs[3];
    pInfo->nMaxLeaf = nMaxLeafHeld.v;
    __cpuid(aRegs, 1);
    memcpy(pInfo->aLeaf1, aRegs, sizeof(aRegs));
    if (nMaxLeafHeld.v >= 4)
    {
        __cpuid(aRegs, 4);
        memcpy(pInfo->aLeaf4, aRegs, sizeof(aRegs));
    }
    __cpuid(aRegs, 0x80000000);
    unsigned int nMaxExtended = aRegs[0];
    if (nMaxExtended == 0x80000000)
        return 1;
    pInfo->nMaxExtendedLeaf = nMaxExtended;
    if (nMaxExtended >= 0x80000001)
    {
        __cpuid(aRegs, 0x80000001);
        memcpy(pInfo->aExtended1, &aRegs[2], sizeof(pInfo->aExtended1));
    }
    if (nMaxExtended >= 0x80000002)
    {
        __cpuid(aRegs, 0x80000002);
        memcpy(&pInfo->aBrand[0], aRegs, sizeof(aRegs));
    }
    if (nMaxExtended >= 0x80000003)
    {
        __cpuid(aRegs, 0x80000003);
        memcpy(&pInfo->aBrand[4], aRegs, sizeof(aRegs));
    }
    if (nMaxExtended >= 0x80000004)
    {
        __cpuid(aRegs, 0x80000004);
        memcpy(&pInfo->aBrand[8], aRegs, sizeof(aRegs));
    }
    if (nMaxExtended >= 0x80000008)
    {
        __cpuid(aRegs, 0x80000008);
        pInfo->nExtended8Ecx = aRegs[2];
    }
    return 2;
}
