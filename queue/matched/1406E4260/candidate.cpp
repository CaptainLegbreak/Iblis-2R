#include <cstring>

struct Stream_1406E4260 { void* pVtbl; unsigned char* pNext; unsigned char* pEnd; };
bool sub_00000001409F16F0(Stream_1406E4260*); // 0x00000001409F16F0
// Reads a little-endian 32-bit value, buffering across stream refills.
// 0x00000001406E4260
bool sub_00000001406E4260(Stream_1406E4260* pThis, unsigned int* pOut) {
    int nAvailable = (int)((unsigned long long)pThis->pEnd - (unsigned long long)pThis->pNext);
    unsigned char buffer[4];
    const unsigned char* pBytes;
    if ((unsigned)nAvailable >= 4) { pBytes=pThis->pNext; pThis->pNext+=4; }
    else {
        int nRemaining=4;
        unsigned char* pDest=buffer;
        while (nAvailable<nRemaining) {
            memcpy(pDest,pThis->pNext,nAvailable);
            pThis->pNext+=nAvailable;
            pDest+=nAvailable;
            nRemaining-=nAvailable;
            if(!sub_00000001409F16F0(pThis)) return false;
            nAvailable=(int)((unsigned long long)pThis->pEnd - (unsigned long long)pThis->pNext);
        }
        memcpy(pDest,pThis->pNext,nRemaining);
        pThis->pNext+=nRemaining;
        pBytes=buffer;
    }
    *pOut=((((unsigned)pBytes[3]<<8)|pBytes[2])<<8|pBytes[1])<<8|pBytes[0];
    return true;
}
