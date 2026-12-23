void sub_0000000140999CF0(void* pObject);   // 0x0000000140999CF0
// iblis: differs used here as the entry constructor on raw storage; its own unit returns the typed object

struct Entry_1409B4E60
{
    int nId;                                // 0x00
    unsigned char nKind;                    // 0x04
    int nZero;                              // 0x08
    const char* szTag;                      // 0x10
    int nValue;                             // 0x18

    Entry_1409B4E60() { sub_0000000140999CF0(this); }
};

struct Description_1408D9220
{
    int nType;                              // 0x00
    bool bFlag;                             // 0x04
    unsigned int nCount;                    // 0x08
    Entry_1409B4E60* pFirst;                // 0x10
    Entry_1409B4E60 aEntries[32];           // 0x18

    Description_1408D9220() : nType(0), bFlag(false), nCount(0), pFirst(nullptr)
    {
        bFlag = false;
        pFirst = aEntries;
    }
};

extern const int g_00000001416714F0[];   // 0x00000001416714F0

void* sub_00000001408D9220(const Description_1408D9220* pDescription);   // 0x00000001408D9220
struct Array_1407B8280;
void sub_00000001407B8280(Array_1407B8280* pArray, void* const& pValue);   // 0x00000001407B8280

// Builds one "ATTR" record of the given kind and id, appends it to the list when it was made, and counts the id up.
// 0x00000001409B4E60
void sub_00000001409B4E60(void* pUnused, void* pList, unsigned char nKind, void* pUnused3, int* pNextId, int nValue)
{
    Description_1408D9220 tBuilder;
    tBuilder.nType = g_00000001416714F0[nKind];
    Entry_1409B4E60* pEntry = &tBuilder.pFirst[tBuilder.nCount++];
    pEntry->nId = *pNextId;
    pEntry->szTag = "ATTR";
    pEntry->nValue = nValue;
    pEntry->nKind = nKind;
    pEntry->nZero = 0;
    void* pItem = sub_00000001408D9220((const Description_1408D9220*)&tBuilder);
    if (pItem)
        sub_00000001407B8280((Array_1407B8280*)pList, *(void*const*)(&pItem));
    ++*pNextId;
}
