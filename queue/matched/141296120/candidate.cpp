struct Node_0000000141296120
{
    char aPad[0x30];
    const char* pData;    // 0x30
    unsigned long long nSize;   // 0x38
};

struct Found_0000000141296120
{
    Node_0000000141296120* pNode;
    void* pBucket;
    void* pEnd;
};

struct Map_0000000141296120
{
    Found_0000000141296120 Find(const void* pKey);   // 0x00000001400845E0
};

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Owner_0000000141296120
{
    void* pUnknown;              // 0x00
    Map_0000000141296120 map;    // 0x08
};

// 0x0000000141296120
bool sub_0000000141296120(Owner_0000000141296120* pOwner, const void* pKey, void* pOut)
{
    Found_0000000141296120 found = pOwner->map.Find(pKey);
    if (!found.pNode)
        return false;
    ((String_1400357E0*)pOut)->assign(found.pNode->pData, found.pNode->nSize);
    return true;
}
