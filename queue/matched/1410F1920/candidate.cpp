struct Key_1410F1920
{
    char pad00[0x38];
    unsigned int n38;                       // 0x38
    unsigned int n3C;                       // 0x3C
    unsigned int n40;                       // 0x40
};

struct Value_1410F1920;

struct Node_1410F1920
{
    char pad00[0x50];
    Value_1410F1920* pValue;                // 0x50
};

struct Found_1410F1920
{
    Node_1410F1920* pNode;                  // 0x00
    void* pOwner;                           // 0x08
    void* pBucket;                          // 0x10
    unsigned long long nHash;               // 0x18
};

struct Table_1410F1920
{
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void Find(Found_1410F1920* pFound, Key_1410F1920* pKey);   // 0x00000001411368D0
};

struct Owner_1410F1920
{
    char pad00[0x20];
    Table_1410F1920 tTable;                 // 0x20
};

struct Object_1410F1920
{
    char pad00[0x68];
    Owner_1410F1920* pOwner;                // 0x68
};

int sub_0000000141135830(Value_1410F1920* pValue, void* pArg);   // 0x0000000141135830

// 0x00000001410F1920
int sub_00000001410F1920(Object_1410F1920* pObject, Key_1410F1920* pKey, void* pArg)
{
    if (!(pKey->n40 & 0xFFFFFF00) && pKey->n40 != 0 && pKey->n3C != 0 && pKey->n38 != 0)
    {
        Found_1410F1920 tFound;
        pObject->pOwner->tTable.Find(&tFound, pKey);
        if (tFound.pNode && tFound.pNode->pValue)
            return sub_0000000141135830(tFound.pNode->pValue, pArg);
    }
    return 0;
}
