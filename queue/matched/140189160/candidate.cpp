// The node's scale times all its ancestors' scales.
struct sub_0000000140189160_Node
{
    char unk0x00[0x30];                    // +0x00
    sub_0000000140189160_Node* pParent;    // +0x30
    char unk0x38[0x48];                    // +0x38
    float fScale;                          // +0x80
};

// 0x0000000140189160
float sub_0000000140189160(sub_0000000140189160_Node* pNode)
{
    return (pNode->pParent ? sub_0000000140189160(pNode->pParent) : 1.0f) * pNode->fScale;
}
