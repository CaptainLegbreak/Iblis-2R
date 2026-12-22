// 0x00000001410D43F0  copies an entry's word list (count word first) to the end of the shared word array and points the
// handle at it
struct Array_1407E47E0{void* pData;unsigned int nSize,nCapacity;};
bool sub_00000001407E47E0(Array_1407E47E0*,unsigned int); // 0x00000001407E47E0
inline bool Reserve_1410D43F0(Array_1407E47E0* p, unsigned int n)
{
    unsigned int nGrow;
    if (!p->nCapacity)
        nGrow = n;
    else
    {
        if (n <= p->nCapacity)
            return true;
        if (!n)
            nGrow = n + 8;
        else
        {
            nGrow = n + 8 + (n >> 1);
            if (nGrow < n)
                return false;
        }
    }
    return sub_00000001407E47E0(p, nGrow);
}
inline bool Resize_1410D43F0(Array_1407E47E0* p,unsigned int n){if(n>p->nSize){if(!Reserve_1410D43F0(p,n))return false;}p->nSize=n;return true;}

void sub_00000001410D5800(unsigned int* pBegin, unsigned int* pEnd);   // 0x00000001410D5800

struct Handle_1410D43F0
{
    unsigned int nOffset;                   // 0x00
    unsigned int nUnused;                   // 0x04
    unsigned int nIndex;                    // 0x08
};

struct Words_1410D43F0
{
    char pad00[0x18];
    unsigned int* pLists;                   // 0x18
    char pad20[0x20];
    Array_1407E47E0 tWords;                 // 0x40

    bool Append(Handle_1410D43F0* pHandle);
};

// 0x00000001410D43F0
bool Words_1410D43F0::Append(Handle_1410D43F0* pHandle)
{
    const unsigned int* pSrc = &pLists[pHandle->nIndex];
    unsigned int nCount = *pSrc + 1;
    unsigned int nOld = tWords.nSize;
    if (!Resize_1410D43F0(&tWords, nOld + nCount))
        return false;
    pHandle->nOffset = (nOld << 2) | 1;
    pHandle->nUnused = 0;
    unsigned int* pDst = (unsigned int*)tWords.pData + nOld;
    unsigned int* pBegin = pDst + 1;
    unsigned int* pEnd = pDst + nCount;
    unsigned int n = nCount;
    while (n)
    {
        *pDst++ = *pSrc++;
        --n;
    }
    sub_00000001410D5800(pBegin, pEnd);
    return true;
}
