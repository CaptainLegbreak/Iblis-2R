extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
struct Header_0000000140E135D0 { short nType; short nCount; };
struct Object_0000000140E135D0 { void* pVtable; Header_0000000140E135D0* pHeader; };

// 0x0000000140E135D0
void sub_0000000140E135D0(Object_0000000140E135D0* __restrict pObject, void* __restrict pUnused, int nMode, int* __restrict pStatus, void* __restrict pDest, const void* __restrict pSource)
{
    int nCount = pObject->pHeader->nCount;
    if (nMode == 1 && pStatus)
        *pStatus = 0;
    if (pDest)
        memcpy(pDest, pSource, nCount * 4);
}
