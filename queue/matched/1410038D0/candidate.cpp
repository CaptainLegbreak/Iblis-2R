// Accessor shape read from the disassembly.

// Prepares the strided buffer through 0x141007540 (element kind 0x1C); when it was not handled there, clears every
// 16-byte element (one memset when the elements are packed).
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Vector4_1410038D0
{
    float x;
    float y;
    float z;
    float w;
};
struct Buffer_1410038D0
{
    char* pData;
    unsigned int nCount;   // 0x08
    unsigned int nStride;   // 0x0C
};
bool sub_0000000141007540(Buffer_1410038D0* pBuffer, void* pArg1, void* pArg2, int nKind);   // 0x0000000141007540

// 0x00000001410038D0
void sub_00000001410038D0(Buffer_1410038D0* pBuffer, void* pArg1, void* pArg2)
{
    if (sub_0000000141007540(pBuffer, pArg1, pArg2, 0x1C))
    {
        return;
    }
    if (pBuffer->pData && pBuffer->nCount)
    {
        if (pBuffer->nStride != sizeof(Vector4_1410038D0))
        {
            for (unsigned int i = 0; i < pBuffer->nCount; ++i)
            {
                *(Vector4_1410038D0*)(pBuffer->pData + i * pBuffer->nStride) = Vector4_1410038D0{};
            }
        }
        else
        {
            memset(pBuffer->pData, 0, pBuffer->nCount * (unsigned int)sizeof(Vector4_1410038D0));
        }
    }
}
