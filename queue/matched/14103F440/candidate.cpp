struct Dims_14103F440
{
    int aSize[3];                           // 0x00

    int Count() const
    {
        int n = aSize[0];
        for (int i = 1; i < 3; ++i)
            n *= aSize[i];
        return n;
    }
};

struct Storage_14103F440
{
    char pad00[0x10];
    void* pData;                            // 0x10
};

struct Object_14103F440
{
    Storage_14103F440* pStorage;            // 0x00
};

void sub_000000014103F330(Object_14103F440* pThis, void* pSource, Dims_14103F440* pDims, void* pFormat, int nElementSize, void* pContext);   // 0x000000014103F330
void sub_00000001410574F0(void* pDest, void* pSource, int nSize);   // 0x00000001410574F0
// iblis: differs the storage here has 4-byte elements; the count is in bytes

// Builds the array through the base step, then runs its storage through 0x1410574F0 in place.
// 0x000000014103F440
Object_14103F440* sub_000000014103F440(Object_14103F440* pThis, void* pSource, Dims_14103F440* pDims, void* pFormat, int nUnused, void* pContext)
{
    sub_000000014103F330(pThis, pSource, pDims, pFormat, 4, pContext);
    if (pThis->pStorage)
        sub_00000001410574F0(pThis->pStorage->pData, pThis->pStorage->pData, pDims->Count() * 4);
    return pThis;
}
