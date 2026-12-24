struct Key_14106D640
{
    char pad00[0x38];
    unsigned int n38;                       // 0x38
    unsigned int n3C;                       // 0x3C
    unsigned int n40;                       // 0x40
};

struct Value_14106D640;

struct Node_14106D640
{
    char pad00[0x50];
    Value_14106D640* pValue;                // 0x50
};

struct Found_14106D640
{
    Node_14106D640* pNode;                  // 0x00
    void* pOwner;                           // 0x08
    void* pBucket;                          // 0x10
    unsigned long long nHash;               // 0x18
};

struct Table_14106D640
{
    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) void Find(Found_14106D640* pFound, Key_14106D640* pKey);   // 0x00000001410B2290
};

struct Owner_14106D640
{
    char pad00[0x20];
    Table_14106D640 tTable;                 // 0x20
};

struct Object_14106D640
{
    char pad00[0x68];
    Owner_14106D640* pOwner;                // 0x68
};

int sub_00000001410B11F0(Value_14106D640* pValue, void* pArg);   // 0x00000001410B11F0

// 0x000000014106D640
int sub_000000014106D640(Object_14106D640* pObject, Key_14106D640* pKey, void* pArg)
{
    if (!(pKey->n40 & 0xFFFFFF00) && pKey->n40 != 0 && pKey->n3C != 0 && pKey->n38 != 0)
    {
        Found_14106D640 tFound;
        pObject->pOwner->tTable.Find(&tFound, pKey);
        if (tFound.pNode && tFound.pNode->pValue)
            return sub_00000001410B11F0(tFound.pNode->pValue, pArg);
    }
    return 0;
}
