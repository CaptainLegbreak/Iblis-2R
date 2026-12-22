#include <malloc.h>

struct PortId { unsigned int a; unsigned short b, c; unsigned char d[8]; };
struct PortEntry { unsigned int nKey; unsigned int n4; unsigned int nValue; unsigned int nC; };
struct PortResult { unsigned int nKey, nValue; };
struct PortRange { unsigned long long nLow; unsigned int nHigh; };
struct PortRequest { unsigned int a, b; };
struct Port_140B4D070 { char pad[0xd0]; void* hPort; };

int sub_0000000140B5C9D0(void* h, unsigned char b, const PortId* pId, PortEntry* pEntries, unsigned int nCount, unsigned int* pnGot, PortRange* pRange);   // 0x0000000140B5C9D0

// The request is read through a volatile pointer: that puts it in r8 ahead of the copy of pThis.
// 0x0000000140B4D070
unsigned int sub_0000000140B4D070(Port_140B4D070* pThis, const PortId& tId, PortResult* pOut, unsigned int nCount, const volatile PortRequest* pRequest)
{
    if (!nCount)
        return 0;
    PortRange tRange;
    tRange.nLow = pRequest->a;
    tRange.nHigh = pRequest->b;
    unsigned int nGot = 0;
    PortEntry* pEntries = (PortEntry*)_alloca(nCount * sizeof(PortEntry));
    PortId tCopy = tId;
    if (sub_0000000140B5C9D0(pThis->hPort, 1, &tCopy, pEntries, nCount, &nGot, &tRange))
        return 0;
    unsigned int n = nCount < nGot ? nCount : nGot;
    for (unsigned int i = 0; i < n; i++) {
        pOut[i].nKey = pEntries[i].nKey;
        pOut[i].nValue = pEntries[i].nValue;
    }
    return n;
}
