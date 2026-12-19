extern "C" void* memcpy(void*,const void*,unsigned long long);
#pragma intrinsic(memcpy)
struct Stream_140753F60 { void* pVtbl; unsigned char* pNext; unsigned char* pEnd; };
bool sub_0000000140A6B400(Stream_140753F60*); // 0x0000000140A6B400
// Reads a little-endian 32-bit value, buffering across stream refills.
// 0x0000000140753F60
bool sub_0000000140753F60(Stream_140753F60* pThis, unsigned int* pOut) {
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
            if(!sub_0000000140A6B400(pThis)) return false;
            nAvailable=(int)((unsigned long long)pThis->pEnd - (unsigned long long)pThis->pNext);
        }
        memcpy(pDest,pThis->pNext,nRemaining);
        pThis->pNext+=nRemaining;
        pBytes=buffer;
    }
    *pOut=((((unsigned)pBytes[3]<<8)|pBytes[2])<<8|pBytes[1])<<8|pBytes[0];
    return true;
}
