struct Buffer_0000000140817650
{
    void* pData;
    unsigned int nSize;
    unsigned int nCapacity;
};

struct Context_140EFAA70
{
    char pad0[0x38];
    void* pField38;
};

struct View_140EFAA70
{
    void* pData;
    unsigned int nSize;
};

extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
bool sub_0000000140817650(Buffer_0000000140817650* pBuffer, unsigned int nCapacity);   // 0x0000000140817650
bool sub_0000000140F52880(void* pContext, Buffer_0000000140817650* pSource, View_140EFAA70* pView);   // 0x0000000140F52880

// 0x0000000140EFAA70
bool sub_0000000140EFAA70(Context_140EFAA70* pContext, Buffer_0000000140817650* pSource, Buffer_0000000140817650* pDest)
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
        if (!sub_0000000140817650(pDest, nCapacity))
            return false;
    }
copy:
    pDest->nSize = nSize;
    memset(pDest->pData, 0, nSize);
    View_140EFAA70 tView;
    tView.pData = pDest->pData;
    tView.nSize = pDest->nSize;
    return sub_0000000140F52880(pContext->pField38, pSource, &tView);
}
