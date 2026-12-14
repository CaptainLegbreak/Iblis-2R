extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Deletable_14141D480
{
    virtual void Destroy(int nFlags);
};

struct Entry_14141D480
{
    void* p00;
    void* p08;
};

struct Array_14141D480
{
    Entry_14141D480* pData;     // 0x00
    unsigned long long nSize;   // 0x08
};

void sub_0000000140A7D770(Entry_14141D480* pEntry);   // 0x0000000140A7D770

struct Object_14141D480
{
    void* pVtbl;                    // 0x00
    Array_14141D480* pEntries;      // 0x08
    int n10;                        // 0x10
    int n14;
    int n18;                        // 0x18
    int n1C;
    Deletable_14141D480* pValue;    // 0x20
    int nKind;                      // 0x28  3: pValue is owned
};

// Clears the object: frees the owned value, resets the counters and clears every entry before emptying the list.
// 0x000000014141D480
void sub_000000014141D480(Object_14141D480* pObject)
{
    pObject->n18 = 0;
    if (pObject->nKind == 3 && pObject->pValue)
        pObject->pValue->Destroy(1);
    pObject->nKind = 0;
    memset(&pObject->n10, 0, sizeof(pObject->n10));
    Array_14141D480* pEntries = pObject->pEntries;
    if (pEntries)
    {
        for (int i = 0; i < pEntries->nSize; ++i)
        {
            sub_0000000140A7D770(&pEntries->pData[i]);
            pEntries = pObject->pEntries;
        }
        pEntries->nSize = 0;
    }
}
