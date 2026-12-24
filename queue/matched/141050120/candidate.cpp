// 0x0000000141050120  copies an entry's word list (count word first) to the end of the shared word array and points the
// handle at it
struct Array_1407736C0{void* pData;unsigned int nSize,nCapacity;};
bool sub_00000001407736C0(Array_1407736C0*,unsigned int); // 0x00000001407736C0
inline bool Reserve_141050120(Array_1407736C0* p, unsigned int n)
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
    return sub_00000001407736C0(p, nGrow);
}
inline bool Resize_141050120(Array_1407736C0* p,unsigned int n){if(n>p->nSize){if(!Reserve_141050120(p,n))return false;}p->nSize=n;return true;}

void sub_0000000141051530(unsigned int* pBegin, unsigned int* pEnd);   // 0x0000000141051530

struct Handle_141050120
{
    unsigned int nOffset;                   // 0x00
    unsigned int nUnused;                   // 0x04
    unsigned int nIndex;                    // 0x08
};

struct Words_141050120
{
    char pad00[0x18];
    unsigned int* pLists;                   // 0x18
    char pad20[0x20];
    Array_1407736C0 tWords;                 // 0x40

    bool Append(Handle_141050120* pHandle);
};

// 0x0000000141050120
bool Words_141050120::Append(Handle_141050120* pHandle)
{
    const unsigned int* pSrc = &pLists[pHandle->nIndex];
    unsigned int nCount = *pSrc + 1;
    unsigned int nOld = tWords.nSize;
    if (!Resize_141050120(&tWords, nOld + nCount))
    return false;
    pHandle->nOffset = (nOld << 2) | 1;
    pHandle->nUnused = 0;
    unsigned int* pDst = (unsigned int*)tWords.pData + nOld;
    unsigned int* pBegin = pDst + 1;
    unsigned int* pEnd = pDst + nCount;
    unsigned int n = nCount;
    while (n)
    {
    --n;
    *pDst++ = *pSrc++;
    }
    sub_0000000141051530(pBegin, pEnd);
    return true;
}
