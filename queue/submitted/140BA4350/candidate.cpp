typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Object_140BA4350
{
    char pad0[0x708];
    unsigned long long nBufferSize;   // 0x708
    char pad710[0xD10 - 0x710];
    unsigned char* pBuffer;           // 0xD10
};

void sub_0000000140BA4200(Object_140BA4350* pObject, unsigned char* pBuffer, unsigned char nType, unsigned long long nSize);   // 0x0000000140BA4200
int sub_0000000140BA42A0(Object_140BA4350* pObject, unsigned long long nSize, int nFlags);   // 0x0000000140BA42A0

// Lazily allocates the object's send buffer, writes a 0x24-byte header and the payload after it, then sends it.
// 0x0000000140BA4350
int sub_0000000140BA4350(Object_140BA4350* pObject, unsigned char nType, const void* pData, unsigned long long nSize)
{
    unsigned char* pBuffer = pObject->pBuffer;
    if (!pBuffer)
    {
        pBuffer = (unsigned char*)gpfn_0000000141998558(pObject->nBufferSize);
        pObject->pBuffer = pBuffer;
        if (!pBuffer)
            return 0x1B;
    }
    sub_0000000140BA4200(pObject, pBuffer, nType, nSize);
    memcpy(pObject->pBuffer + 0x24, pData, nSize);
    return sub_0000000140BA42A0(pObject, nSize + 0x24, 0);
}
