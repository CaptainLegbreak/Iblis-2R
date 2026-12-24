struct Dims_14103D4C0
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

struct Storage_14103D4C0
{
    char pad00[0x10];
    void* pData;                            // 0x10
};

struct Object_14103D4C0
{
    Storage_14103D4C0* pStorage;            // 0x00
};

void sub_000000014103D3F0(Object_14103D4C0* pThis, void* pSource, Dims_14103D4C0* pDims, void* pFormat);   // 0x000000014103D3F0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001410574F0(void* pDest, void* pSource, int nSize);   // 0x00000001410574F0
// iblis: differs the storage here has 4-byte elements; the count is in bytes

// Builds the array through the base step, then runs its storage through 0x1410574F0 in place.
// 0x000000014103D4C0
Object_14103D4C0* sub_000000014103D4C0(Object_14103D4C0* pThis, void* pSource, Dims_14103D4C0* pDims, void* pFormat)
{
    sub_000000014103D3F0(pThis, pSource, pDims, pFormat);
    if (pThis->pStorage)
        sub_00000001410574F0(pThis->pStorage->pData, pThis->pStorage->pData, pDims->Count() * 4);
    return pThis;
}
