struct Entry_1411B08D0
{
    char aData[0x10];
};

struct EntryList_1411B08D0
{
    Entry_1411B08D0* pEntries;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct List_1407245B0;

struct Message_1411B08D0
{
    void* pVtbl;                            // 0x00
    EntryList_1411B08D0* pList;             // 0x08
    unsigned int nHasBits;                  // 0x10
    int nPad14;                             // 0x14
    long long nValue18;                     // 0x18
    long long nValue20;                     // 0x20
    char aChildren[0x18];                   // 0x28
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

void sub_0000000140A7D770(Entry_1411B08D0* pEntry);   // 0x0000000140A7D770

// Resets the message fields, clears its child list and every entry of its entry list.
// 0x00000001411B08D0
void sub_00000001411B08D0(Message_1411B08D0* pThis)
{
    memset(&pThis->nValue18, 0, static_cast<unsigned long long>(reinterpret_cast<char*>(&pThis->nValue20) - reinterpret_cast<char*>(&pThis->nValue18)) + sizeof(pThis->nValue20));
    sub_00000001407245B0((List_1407245B0*)pThis->aChildren);
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    EntryList_1411B08D0* pList = pThis->pList;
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
