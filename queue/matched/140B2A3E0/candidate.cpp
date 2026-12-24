#include <cstring>

typedef void* (*AllocFunc_140B00910)(unsigned long long nSize);
extern AllocFunc_140B00910 gpfn_00000001418A8548;   // 0x00000001418A8548


struct Object_140B2A3E0
{
    char pad0[0x708];
    unsigned long long nBufferSize;   // 0x708
    char pad710[0xD10 - 0x710];
    unsigned char* pBuffer;           // 0xD10
};

void sub_0000000140B2A290(Object_140B2A3E0* pObject, unsigned char* pBuffer, unsigned char nType, unsigned long long nSize);   // 0x0000000140B2A290
int sub_0000000140B2A330(Object_140B2A3E0* pObject, unsigned long long nSize, int nFlags);   // 0x0000000140B2A330

// Lazily allocates the object's send buffer, writes a 0x24-byte header and the payload after it, then sends it.
// 0x0000000140B2A3E0
int sub_0000000140B2A3E0(Object_140B2A3E0* pObject, unsigned char nType, const void* pData, unsigned long long nSize)
{
    unsigned char* pBuffer = pObject->pBuffer;
    if (!pBuffer)
    {
        pBuffer = (unsigned char*)gpfn_00000001418A8548(pObject->nBufferSize);
        pObject->pBuffer = pBuffer;
        if (!pBuffer)
            return 0x1B;
    }
    sub_0000000140B2A290(pObject, pBuffer, nType, nSize);
    memcpy(pObject->pBuffer + 0x24, pData, nSize);
    return sub_0000000140B2A330(pObject, nSize + 0x24, 0);
}
