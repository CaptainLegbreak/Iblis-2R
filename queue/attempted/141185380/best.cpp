struct Entry_141185380
{
    char aData[0x10];
};

struct EntryList_141185380
{
    Entry_141185380* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct List_1407245B0;

struct Message_141185380
{
    void* pVtbl;                            // 0x00
    EntryList_141185380* pList;             // 0x08
    unsigned int nHasBits;                  // 0x10
    int nPad14;                             // 0x14
    char aChildren[0x18];                   // 0x18
    int nValue30;                           // 0x30
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

void sub_0000000140A7D770(Entry_141185380* pEntry);   // 0x0000000140A7D770

// Resets the message fields, clears its child list and every entry of its entry list.
// 0x0000000141185380
void sub_0000000141185380(Message_141185380* pThis)
{
    pThis->nValue30 = 0;
    sub_00000001407245B0((List_1407245B0*)pThis->aChildren);
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    EntryList_141185380* pList = pThis->pList;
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
