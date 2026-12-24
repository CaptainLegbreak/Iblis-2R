struct Entry_140E801B0;
struct Text_140774F60;
struct TextView_140774F60;
bool sub_0000000140774F60(const Text_140774F60& tText, const TextView_140774F60& tView);   // 0x0000000140774F60

struct List_140E801B0
{
    char pad00[0x58];                       // 0x00
    char** ppEntries;                       // 0x58
    unsigned int nCount;                           // 0x60
};

struct Key_140E801B0
{
    void* p0;                               // 0x00
    int n8;                                 // 0x08
};

// Finds the entry whose name (+0x50) matches the key; a list of one with an empty key returns its only entry.
// 0x0000000140E801B0
char* sub_0000000140E801B0(List_140E801B0* pList, Key_140E801B0* pKey)
{
    unsigned int nCount = pList->nCount;
    if (nCount == 1 && pKey->n8 == 0)
        return pList->ppEntries[0];
    for (char** pp = pList->ppEntries, **ppEnd = pList->ppEntries + nCount; pp != ppEnd; ++pp)
    {
        char* pEntry = *pp;
        if (pEntry && sub_0000000140774F60(*(const Text_140774F60*)(pEntry + 0x50), *(const TextView_140774F60*)pKey))
            return pEntry;
    }
    return nullptr;
}
