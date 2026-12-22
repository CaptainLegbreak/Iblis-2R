typedef unsigned long long U64;

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// One exported entry: the key, its name, an id and a text.
struct Pair_140C167F0
{
    U64 nKey;                       // 0x00
    String_140035890 tName;         // 0x08
    int nId;                        // 0x30
    String_140035890 tText;         // 0x38
};

struct Array_140C167F0
{
    Pair_140C167F0* data;           // 0x00
    U64 size;                       // 0x08
    U64 capacity : 63;              // 0x10
    U64 notOwned : 1;
};
struct Array;
void sub_0000000140C6A820(Array* self, U64 required);   // 0x0000000140C6A820

// A red-black tree node: parent, left, right, then the value.
struct Node_140C167F0
{
    Node_140C167F0* pParent;        // 0x00
    Node_140C167F0* pLeft;          // 0x08
    Node_140C167F0* pRight;         // 0x10
    char pad18[8];
    U64 nKey;                       // 0x20
    char pad28[8];
    String_140035890 tName;         // 0x30  (the view: data, size)
    char pad58[0x80 - 0x58];
    int nId;                        // 0x80
    char pad84[4];
    String_140035890 tText;         // 0x88
};

// The tree iterator's ++.
inline Node_140C167F0* Next_140C167F0(Node_140C167F0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        struct { Node_140C167F0* v; } pTemp = { pNode->pParent };
        while (pNode == pTemp.v->pRight)
        {
            pNode = pTemp.v;
            pTemp.v = pTemp.v->pParent;
        }
        if (pNode->pRight != pTemp.v)
            pNode = pTemp.v;
    }
    return pNode;
}

struct Table_140C167F0
{
    char pad0000[0x7158];
    Node_140C167F0 tAnchor;         // 0x7158; its left is the first node

    void sub_0000000140C167F0(Array_140C167F0* pOut);
};

// Appends every entry of the table, in key order, to the array.
// 0x0000000140C167F0
void Table_140C167F0::sub_0000000140C167F0(Array_140C167F0* pOut)
{
    for (Node_140C167F0* pNode = tAnchor.pLeft; pNode != &tAnchor; pNode = Next_140C167F0(pNode))
    {
        if (pOut->size == pOut->capacity)
            sub_0000000140C6A820(reinterpret_cast<Array*>(pOut), pOut->capacity + 1);
        Pair_140C167F0* pPair = pOut->data + pOut->size;
        pPair->nKey = pNode->nKey;
        sub_000000014005CDA0(&pPair->tName, pNode->tName.pData, pNode->tName.nSize);
        pPair->nId = pNode->nId;
        sub_000000014005CDA0(&pPair->tText, pNode->tText.pData, pNode->tText.nSize);
        ++pOut->size;
    }
}
