// 0x0000000141A663C0  hash-map lookup: hashes the key with the map's hash function (+0x08) and returns the value
// (+0x08) of the node 0x141A65DC0 finds for it
// D2R-only (library hash table).

struct sub_0000000141A663C0_Node
{
    void* pKey;                                        // +0x00
    void* pValue;                                      // +0x08
};

struct sub_0000000141A663C0_Map
{
    void* p00;                                         // +0x00
    int (*pfHash)(void* pKey);                         // +0x08
};

sub_0000000141A663C0_Node* sub_0000000141A65DC0(sub_0000000141A663C0_Map* pMap, void* pKey, int nHash);   // 0x0000000141A65DC0

// 0x0000000141A663C0
void* sub_0000000141A663C0(sub_0000000141A663C0_Map* pMap, void* pKey)
{
    return sub_0000000141A65DC0(pMap, pKey, pMap->pfHash(pKey))->pValue;
}
