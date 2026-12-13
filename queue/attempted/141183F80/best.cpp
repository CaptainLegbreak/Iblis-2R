extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Entry_141183F80
{
    char aData[0x10];
};

struct EntryList_141183F80
{
    Entry_141183F80* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct Child_141183F80;

struct Message_141183F80
{
    void* pVtbl;                            // 0x00
    EntryList_141183F80* pList;             // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    Child_141183F80* pChild;                // 0x18
};

void sub_0000000141179810(Child_141183F80* pChild);   // 0x0000000141179810
void sub_0000000140A7D770(Entry_141183F80* pEntry);   // 0x0000000140A7D770

// Clears the child submessage when present, the has-bits and every entry of the entry list.
// 0x0000000141183F80
void sub_0000000141183F80(Message_141183F80* pThis)
{
    if (pThis->nHasBits & 1)
    {
        if (pThis->pChild)
            sub_0000000141179810(pThis->pChild);
    }
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    EntryList_141183F80* pList = pThis->pList;
    if (pList)
    {
        for (int i = 0; (unsigned long long)i < pList->nCount; ++i)
        {
            sub_0000000140A7D770(&pList->pEntries[i]);
            pList = pThis->pList;
        }
        pList->nCount = 0;
    }
}
