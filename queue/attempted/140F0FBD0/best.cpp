struct Block_14093C0B0
{
    float aValues[6];
};

__declspec(align(16))
extern Block_14093C0B0 g_0000000141F96560;   // 0x0000000141F96560

void sub_00000001409320F0(Block_14093C0B0* pBounds, const Block_14093C0B0* pOther);   // 0x00000001409320F0

struct Query_140F0FBD0
{
    char unk0x00[0x0C];
    int nMask;                              // 0x0C
};

struct Child_140F0FBD0;

struct Shape_140F0FBD0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual Block_14093C0B0 Bounds(Child_140F0FBD0** ppChild, const Query_140F0FBD0* pQuery);   // +0x18
};

struct Child_140F0FBD0
{
    char unk0x00[0x18];
    Shape_140F0FBD0* pShape;                // 0x18
};

struct Node_140F0FBD0
{
    char unk0x000[0x1A0];
    Child_140F0FBD0** ppChildren;           // 0x1A0
    unsigned int nChildCount;               // 0x1A8
};

// The bounds of the node's children that have a shape, merged into an empty block (left empty when the query's
// mask is clear).
// 0x0000000140F0FBD0
Block_14093C0B0 sub_0000000140F0FBD0(Node_140F0FBD0* pNode, const Query_140F0FBD0* pQuery)
{
    Block_14093C0B0 tBounds = g_0000000141F96560;
    if (pQuery->nMask)
    {
        Child_140F0FBD0** ppEnd = pNode->ppChildren + pNode->nChildCount;
        for (Child_140F0FBD0** pp = pNode->ppChildren; pp != ppEnd; ++pp)
        {
            Shape_140F0FBD0* pShape = *pp ? (*pp)->pShape : nullptr;
            if (pShape)
            {
                Block_14093C0B0 tChild = pShape->Bounds(pp, pQuery);
                sub_00000001409320F0(&tBounds, &tChild);
            }
        }
    }
    return tBounds;
}
