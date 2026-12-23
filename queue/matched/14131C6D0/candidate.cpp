struct Node_000000014131C6D0
{
    char aPad[0x30];
    const char* pData;    // 0x30
    unsigned long long nSize;   // 0x38
};

struct Found_000000014131C6D0
{
    Node_000000014131C6D0* pNode;
    void* pBucket;
    void* pEnd;
};

struct Map_000000014131C6D0
{
    Found_000000014131C6D0 Find(const void* pKey);   // 0x0000000140095180
};

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

struct Owner_000000014131C6D0
{
    void* pUnknown;              // 0x00
    Map_000000014131C6D0 map;    // 0x08
};

// 0x000000014131C6D0
bool sub_000000014131C6D0(Owner_000000014131C6D0* pOwner, const void* pKey, void* pOut)
{
    Found_000000014131C6D0 found = pOwner->map.Find(pKey);
    if (!found.pNode)
        return false;
    ((String_140035890*)pOut)->assign(found.pNode->pData, found.pNode->nSize);
    return true;
}
