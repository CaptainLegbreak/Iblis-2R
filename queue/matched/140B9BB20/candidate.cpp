typedef unsigned long long U64;

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// One exported entry: the key, its name, an id and a text.
struct Pair_140B9BB20
{
    U64 nKey;                       // 0x00
    String_1400357E0 tName;         // 0x08
    int nId;                        // 0x30
    String_1400357E0 tText;         // 0x38
};

struct Array_140B9BB20
{
    Pair_140B9BB20* data;           // 0x00
    U64 size;                       // 0x08
    U64 capacity : 63;              // 0x10
    U64 notOwned : 1;
};
struct Array;
void sub_0000000140BEF3D0(Array* self, U64 required);   // 0x0000000140BEF3D0

// A red-black tree node: parent, left, right, then the value.
struct Node_140B9BB20
{
    Node_140B9BB20* pParent;        // 0x00
    Node_140B9BB20* pLeft;          // 0x08
    Node_140B9BB20* pRight;         // 0x10
    char pad18[8];
    U64 nKey;                       // 0x20
    char pad28[8];
    String_1400357E0 tName;         // 0x30  (the view: data, size)
    char pad58[0x80 - 0x58];
    int nId;                        // 0x80
    char pad84[4];
    String_1400357E0 tText;         // 0x88
};

// The tree iterator's ++.
inline Node_140B9BB20* Next_140B9BB20(Node_140B9BB20* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        struct { Node_140B9BB20* v; } pTemp = { pNode->pParent };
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

struct Table_140B9BB20
{
    char pad0000[0x7158];
    Node_140B9BB20 tAnchor;         // 0x7158; its left is the first node

    void sub_0000000140B9BB20(Array_140B9BB20* pOut);
};

// Appends every entry of the table, in key order, to the array.
// 0x0000000140B9BB20
void Table_140B9BB20::sub_0000000140B9BB20(Array_140B9BB20* pOut)
{
    for (Node_140B9BB20* pNode = tAnchor.pLeft; pNode != &tAnchor; pNode = Next_140B9BB20(pNode))
    {
        if (pOut->size == pOut->capacity)
            sub_0000000140BEF3D0(reinterpret_cast<Array*>(pOut), pOut->capacity + 1);
        Pair_140B9BB20* pPair = pOut->data + pOut->size;
        pPair->nKey = pNode->nKey;
        sub_000000014005CDB0(&pPair->tName, pNode->tName.pData, pNode->tName.nSize);
        pPair->nId = pNode->nId;
        sub_000000014005CDB0(&pPair->tText, pNode->tText.pData, pNode->tText.nSize);
        ++pOut->size;
    }
}
