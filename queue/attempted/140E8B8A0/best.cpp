struct Block_1408CA840
{
    float aValues[6];
};

__declspec(align(16))
extern Block_1408CA840 g_0000000141EA7150;   // 0x0000000141EA7150

void sub_00000001408C0880(Block_1408CA840* pBounds, const Block_1408CA840* pOther);   // 0x00000001408C0880

struct Query_140E8B8A0
{
    char unk0x00[0x0C];
    int nMask;                              // 0x0C
};

struct Child_140E8B8A0;

struct Shape_140E8B8A0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual Block_1408CA840 Bounds(Child_140E8B8A0** ppChild, const Query_140E8B8A0* pQuery);   // +0x18
};

struct Child_140E8B8A0
{
    char unk0x00[0x18];
    Shape_140E8B8A0* pShape;                // 0x18
};

struct Node_140E8B8A0
{
    char unk0x000[0x1A0];
    Child_140E8B8A0** ppChildren;           // 0x1A0
    unsigned int nChildCount;               // 0x1A8
};

// The bounds of the node's children that have a shape, merged into an empty block (left empty when the query's
// mask is clear).
// 0x0000000140E8B8A0
Block_1408CA840 sub_0000000140E8B8A0(Node_140E8B8A0* pNode, const Query_140E8B8A0* pQuery)
{
    Block_1408CA840 tBounds = g_0000000141EA7150;
    if (pQuery->nMask)
    {
        Child_140E8B8A0** ppEnd = pNode->ppChildren + pNode->nChildCount;
        for (Child_140E8B8A0** pp = pNode->ppChildren; pp != ppEnd; ++pp)
        {
            Shape_140E8B8A0* pShape = *pp ? (*pp)->pShape : nullptr;
            if (pShape)
            {
                Block_1408CA840 tChild = pShape->Bounds(pp, pQuery);
                sub_00000001408C0880(&tBounds, &tChild);
            }
        }
    }
    return tBounds;
}
