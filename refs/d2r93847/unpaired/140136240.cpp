struct sub_0000000140136240_Node
{
    char _unk0x00[0x40];
    void* pKey;                                      // +0x40
    char _unk0x48[0x100];
    sub_0000000140136240_Node* pNext;                // +0x148
};

extern sub_0000000140136240_Node* g_0000000142A4DB90;   // 0x0000000142A4DB90

// 0x0000000140136240
sub_0000000140136240_Node* sub_0000000140136240(void* pKey)
{
    for (sub_0000000140136240_Node* pNode = g_0000000142A4DB90; pNode; pNode = pNode->pNext)
    {
        if (pNode->pKey == pKey)
        {
            return pNode;
        }
    }

    return nullptr;
}
