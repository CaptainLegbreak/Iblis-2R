// Accessor shape read from the disassembly.

// Prepares the strided buffer through 0x14108B810 (element kind 0x1C); when it was not handled there, clears every
// 16-byte element (one memset when the elements are packed).
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Vector4_141087BA0
{
    float x;
    float y;
    float z;
    float w;
};
struct Buffer_141087BA0
{
    char* pData;
    unsigned int nCount;   // 0x08
    unsigned int nStride;   // 0x0C
};
bool sub_000000014108B810(Buffer_141087BA0* pBuffer, void* pArg1, void* pArg2, int nKind);   // 0x000000014108B810

// 0x0000000141087BA0
void sub_0000000141087BA0(Buffer_141087BA0* pBuffer, void* pArg1, void* pArg2)
{
    if (sub_000000014108B810(pBuffer, pArg1, pArg2, 0x1C))
    {
        return;
    }
    if (pBuffer->pData && pBuffer->nCount)
    {
        if (pBuffer->nStride != sizeof(Vector4_141087BA0))
        {
            for (unsigned int i = 0; i < pBuffer->nCount; ++i)
            {
                *(Vector4_141087BA0*)(pBuffer->pData + i * pBuffer->nStride) = Vector4_141087BA0{};
            }
        }
        else
        {
            memset(pBuffer->pData, 0, pBuffer->nCount * (unsigned int)sizeof(Vector4_141087BA0));
        }
    }
}
