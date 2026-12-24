struct Buffer_00000001407A6530
{
    void* pData;
    unsigned int nSize;
    unsigned int nCapacity;
};

struct Context_140E76740
{
    char pad0[0x38];
    void* pField38;
};

struct View_140E76740
{
    void* pData;
    unsigned int nSize;
};

extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
bool sub_00000001407A6530(Buffer_00000001407A6530* pBuffer, unsigned int nCapacity);   // 0x00000001407A6530
bool sub_0000000140ECE550(void* pContext, Buffer_00000001407A6530* pSource, View_140E76740* pView);   // 0x0000000140ECE550

// 0x0000000140E76740
bool sub_0000000140E76740(Context_140E76740* pContext, Buffer_00000001407A6530* pSource, Buffer_00000001407A6530* pDest)
{
    unsigned int nSize = pSource->nSize;
    if (nSize > pDest->nSize)
    {
        unsigned int nCapacity = pDest->nCapacity;
        if (nCapacity == 0)
            nCapacity = nSize;
        else if (nSize > nCapacity)
        {
            if (nSize == 0)
                nCapacity = nSize + 8;
            else
            {
                nCapacity = nSize + 8 + (nSize >> 1);
                if (nCapacity < nSize)
                    return false;
            }
        }
        else
            goto copy;
        if (!sub_00000001407A6530(pDest, nCapacity))
            return false;
    }
copy:
    pDest->nSize = nSize;
    memset(pDest->pData, 0, nSize);
    View_140E76740 tView;
    tView.pData = pDest->pData;
    tView.nSize = pDest->nSize;
    return sub_0000000140ECE550(pContext->pField38, pSource, &tView);
}
