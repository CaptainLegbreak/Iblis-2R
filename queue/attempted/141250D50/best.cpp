// Releases the owned handle when the flag says it is held, clears the flags, then destroys every 16-byte entry of
// the array and empties it.
struct Entry_141250D50
{
    void* p0;
    void* p8;
};
struct Array_141250D50
{
    Entry_141250D50* pData;
    unsigned long long nCount;
};
struct Object_141250D50
{
    void* unk0x00;
    Array_141250D50* pArray;   // 0x08
    unsigned int nFlags;   // 0x10
    unsigned int unk0x14;
    void* pHandle;   // 0x18
};
void sub_00000001412542A0(void* pHandle);   // 0x00000001412542A0
void sub_0000000140A7D770(Entry_141250D50* pEntry);   // 0x0000000140A7D770

// 0x0000000141250D50
void sub_0000000141250D50(Object_141250D50* pThis)
{
    if ((pThis->nFlags & 1) && pThis->pHandle)
    {
        sub_00000001412542A0(pThis->pHandle);
    }
    long long nIndex = 0;
    pThis->nFlags = (unsigned int)nIndex;
    if (!pThis->pArray)
    {
        return;
    }
    if (pThis->pArray)
    {
        Array_141250D50* pArray = pThis->pArray;
        int i = 0;
        while ((unsigned long long)nIndex < pArray->nCount)
        {
            sub_0000000140A7D770(&pArray->pData[nIndex]);
            pArray = pThis->pArray;
            nIndex = ++i;
        }
        pArray->nCount = 0;
    }
}
