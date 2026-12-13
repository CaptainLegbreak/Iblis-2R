struct Entry_14117EC90
{
    char aData[0x10];
};

struct EntryList_14117EC90
{
    Entry_14117EC90* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct Message_14117EC90
{
    void* pVtbl;                            // 0x00
    EntryList_14117EC90* pList;             // 0x08
    unsigned int nHasBits;                  // 0x10
    int nPad14;                             // 0x14
    int nValue18;                           // 0x18
    int nValue1C;                           // 0x1C
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

void sub_0000000140A7D770(Entry_14117EC90* pEntry);   // 0x0000000140A7D770

// Resets the message fields and clears every entry of its list.
// 0x000000014117EC90
void sub_000000014117EC90(Message_14117EC90* pThis)
{
    if (pThis->nHasBits & 0x1F)
    {
        memset(&pThis->nValue18, 0, sizeof(pThis->nValue18));
        pThis->nValue1C = 1;
    }
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    EntryList_14117EC90* pList = pThis->pList;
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
