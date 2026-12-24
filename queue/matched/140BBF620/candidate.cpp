// 0x0000000140BBF620  adds a key and, depth first, every key it depends on to a fixed-capacity list,
// skipping keys already in the list; dependencies come from the object the global table maps the key to.

void* sub_0000000140BBF590(unsigned long long nKey);   // 0x0000000140BBF590

struct KeyList_140BBF620
{
    unsigned long long* pData;      // 0x00
    unsigned long long nCount;      // 0x08
    unsigned long long nCapacity;   // 0x10  top bit is a flag
};

struct Object_140BBF620
{
    char aUnknown000[0x118];
    unsigned long long* pDependencies;  // 0x118
    unsigned long long nDependencies;   // 0x120
};

// 0x0000000140BBF620
void sub_0000000140BBF620(unsigned long long nKey, KeyList_140BBF620* pList)
{
    Object_140BBF620* pObject = (Object_140BBF620*)sub_0000000140BBF590(nKey);
    if (!pObject)
        return;
    for (unsigned long long* p = pList->pData; p != pList->pData + pList->nCount; ++p)
    {
        if (*p == nKey)
            return;
    }
    for (int i = 0; i < pObject->nDependencies; ++i)
    {
        unsigned long long nDependency = pObject->pDependencies[i];
        if (nDependency != nKey)
            sub_0000000140BBF620(nDependency, pList);
    }
    if (pList->nCount < (pList->nCapacity & 0x7FFFFFFFFFFFFFFFull))
    {
        pList->pData[pList->nCount] = nKey;
        ++pList->nCount;
    }
}
