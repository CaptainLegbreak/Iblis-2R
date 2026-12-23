struct Entry_140F044E0;
struct Text_1407E6080;
struct TextView_1407E6080;
bool sub_00000001407E6080(const Text_1407E6080& tText, const TextView_1407E6080& tView);   // 0x00000001407E6080

struct List_140F044E0
{
    char pad00[0x58];                       // 0x00
    char** ppEntries;                       // 0x58
    unsigned int nCount;                           // 0x60
};

struct Key_140F044E0
{
    void* p0;                               // 0x00
    int n8;                                 // 0x08
};

// Finds the entry whose name (+0x50) matches the key; a list of one with an empty key returns its only entry.
// 0x0000000140F044E0
char* sub_0000000140F044E0(List_140F044E0* pList, Key_140F044E0* pKey)
{
    unsigned int nCount = pList->nCount;
    if (nCount == 1 && pKey->n8 == 0)
        return pList->ppEntries[0];
    for (char** pp = pList->ppEntries, **ppEnd = pList->ppEntries + nCount; pp != ppEnd; ++pp)
    {
        char* pEntry = *pp;
        if (pEntry && sub_00000001407E6080(*(const Text_1407E6080*)(pEntry + 0x50), *(const TextView_1407E6080*)pKey))
            return pEntry;
    }
    return nullptr;
}
