struct sub_0000000141048F20_Key
{
    int nId;
    int nPad;
};

struct sub_0000000141048F20_Node
{
    void* pVTable;                                   // +0x00
    char tValue[0x8];                                // +0x08
};

sub_0000000141048F20_Node** sub_0000000141049D70(sub_0000000141048F20_Key tKey);   // 0x0000000141049D70

// 0x0000000141048F20
void* sub_0000000141048F20(int nId, void* pUnused)
{
    sub_0000000141048F20_Key tKey;
    tKey.nId = nId;
    sub_0000000141048F20_Node* pNode = *sub_0000000141049D70(tKey);
    return pNode ? pNode->tValue : nullptr;
}
