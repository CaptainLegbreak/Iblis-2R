void sub_00000001409270B0(void* pObject);   // 0x00000001409270B0
// iblis: differs used here as the entry constructor on raw storage; its own unit returns the typed object

struct Entry_140942210
{
    int nId;                                // 0x00
    unsigned char nKind;                    // 0x04
    int nZero;                              // 0x08
    const char* szTag;                      // 0x10
    int nValue;                             // 0x18

    Entry_140942210() { sub_00000001409270B0(this); }
};

struct Key_1409EEA70
{
    int nType;                              // 0x00
    bool bFlag;                             // 0x04
    unsigned int nCount;                    // 0x08
    Entry_140942210* pFirst;                // 0x10
    Entry_140942210 aEntries[32];           // 0x18

    Key_1409EEA70() : nType(0), bFlag(false), nCount(0), pFirst(nullptr)
    {
        bFlag = false;
        pFirst = aEntries;
    }
};

extern const int g_000000014158F770[];   // 0x000000014158F770

void* sub_0000000140867D20(const Key_1409EEA70* pDescription);   // 0x0000000140867D20
struct Array_1407485D0;
void sub_00000001407485D0(Array_1407485D0* pArray, void* const& pValue);   // 0x00000001407485D0

// Builds one "ATTR" record of the given kind and id, appends it to the list when it was made, and counts the id up.
// 0x0000000140942210
void sub_0000000140942210(void* pUnused, void* pList, unsigned char nKind, void* pUnused3, int* pNextId, int nValue)
{
    Key_1409EEA70 tBuilder;
    tBuilder.nType = g_000000014158F770[nKind];
    Entry_140942210* pEntry = &tBuilder.pFirst[tBuilder.nCount++];
    pEntry->nId = *pNextId;
    pEntry->szTag = "ATTR";
    pEntry->nValue = nValue;
    pEntry->nKind = nKind;
    pEntry->nZero = 0;
    void* pItem = sub_0000000140867D20((const Key_1409EEA70*)&tBuilder);
    if (pItem)
        sub_00000001407485D0((Array_1407485D0*)pList, *(void*const*)(&pItem));
    ++*pNextId;
}
