// 0x0000000140121390  resizes a byte array, zero-filling what it adds


#include <cstring>

struct Array_1400E8220
{
    char* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};

struct ByteArray_00000001400E81B0;

void* sub_00000001400E8220(Array_1400E8220* pArray, unsigned long long nRequired);   // 0x00000001400E8220
void sub_00000001400E81B0(ByteArray_00000001400E81B0* pArray, unsigned char* pDest);   // 0x00000001400E81B0

inline void ByteArray_Erase(Array_1400E8220* pArray, char* pFirst, char* pLast)
{
    if (pFirst != pLast)
    {
        unsigned long long nTail = (pArray->pData + pArray->nCount) - pLast;
        memcpy(pFirst, pLast, nTail);
        pArray->nCount = (pFirst - pArray->pData) + nTail;
    }
}

// 0x0000000140121390
void sub_0000000140121390(Array_1400E8220* pArray, unsigned long long nSize)
{
    if (nSize < pArray->nCount)
    {
        ByteArray_Erase(pArray, pArray->pData + nSize, pArray->pData + pArray->nCount);
    }
    else if (nSize > pArray->nCount)
    {
        if (nSize > pArray->nCapacity)
        {
            void* pMemory = sub_00000001400E8220(pArray, nSize);
            sub_00000001400E81B0(reinterpret_cast<ByteArray_00000001400E81B0*>(pArray), static_cast<unsigned char*>(pMemory));
            pArray->bNotOwned = 0;
            pArray->pData = static_cast<char*>(pMemory);
        }
        char* pEnd = pArray->pData + pArray->nCount;
        memset(pEnd, 0, (pArray->pData + nSize) - pEnd);
        pArray->nCount = nSize;
    }
}
