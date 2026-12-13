extern "C" void* __cdecl memset(void* pDst, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct List_1407245B0
{
    void** ppItems;             // 0x00
    int nCount;                 // 0x08
};
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Entry_14075C670
{
    char _unk0x00[0x10];
};
void sub_0000000140A7D770(Entry_14075C670* pEntry);   // 0x0000000140A7D770

struct Array_14075C670
{
    Entry_14075C670* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct Object_14075C670
{
    void* p00;                              // 0x00
    Array_14075C670* pArray;                // 0x08
    int n10;                                // 0x10
    List_1407245B0 tList;                   // 0x18
    char _unk0x28[0x08];                    // 0x28
    int anState[5];                         // 0x30
};

// Resets the object: clears its fields and list, and releases every entry of its array.
// 0x000000014075C670
void sub_000000014075C670(Object_14075C670* pThis)
{
    memset(pThis->anState, 0, sizeof(pThis->anState));
    sub_00000001407245B0(&pThis->tList);
    memset(&pThis->n10, 0, sizeof(pThis->n10));
    if (pThis->pArray)
    {
        for (int i = 0; i < pThis->pArray->nCount; ++i)
        {
            sub_0000000140A7D770(&pThis->pArray->pEntries[i]);
        }
        pThis->pArray->nCount = 0;
    }
}
