// Prepares the strided buffer through 0x141007540 (element kind 4); when it was not handled there, clears every
// 16-byte element (one memset when the elements are packed).
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Vector4_141003690
{
    float x;
    float y;
    float z;
    float w;
};
struct Buffer_141003690
{
    char* pData;
    unsigned int nCount;   // 0x08
    unsigned int nStride;   // 0x0C
};
bool sub_0000000141007540(Buffer_141003690* pBuffer, void* pArg1, void* pArg2, int nKind);   // 0x0000000141007540

// 0x0000000141003690
void sub_0000000141003690(Buffer_141003690* pBuffer, void* pArg1, void* pArg2)
{
    if (sub_0000000141007540(pBuffer, pArg1, pArg2, 4))
    {
        return;
    }
    if (pBuffer->pData && pBuffer->nCount)
    {
        if (pBuffer->nStride != sizeof(Vector4_141003690))
        {
            for (unsigned int i = 0; i < pBuffer->nCount; ++i)
            {
                *(Vector4_141003690*)(pBuffer->pData + i * pBuffer->nStride) = Vector4_141003690{};
            }
        }
        else
        {
            memset(pBuffer->pData, 0, pBuffer->nCount * (unsigned int)sizeof(Vector4_141003690));
        }
    }
}
