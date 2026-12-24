struct Dims_14103D9B0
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

struct Storage_14103D9B0
{
    char pad00[0x10];
    void* pData;                            // 0x10
};

struct Object_14103D9B0
{
    Storage_14103D9B0* pStorage;            // 0x00
};

void sub_000000014103D6D0(Object_14103D9B0* pThis, void* pSource, Dims_14103D9B0* pDims, int nFormat, int nElementSize, void* pContext);   // 0x000000014103D6D0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_0000000141057490(void* pDest, void* pSource, int nSize);   // 0x0000000141057490
// iblis: differs the storage here has 4-byte elements; the count is in bytes

// Builds the array through the base step, then runs its storage through 0x141057490 in place.
// 0x000000014103D9B0
Object_14103D9B0* sub_000000014103D9B0(Object_14103D9B0* pThis, void* pSource, Dims_14103D9B0* pDims, int nUnused, int nElementSize, void* pContext)
{
    sub_000000014103D6D0(pThis, pSource, pDims, 6, nElementSize, pContext);
    if (pThis->pStorage)
        sub_0000000141057490(pThis->pStorage->pData, pThis->pStorage->pData, pDims->Count() * 4);
    return pThis;
}
