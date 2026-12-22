struct Node_140D18210
{
    char pad00[0x8];
    Node_140D18210* pLeft;          // 0x08
    Node_140D18210* pRight;         // 0x10
    char pad18[0x8];
    unsigned char nKey;             // 0x20
};

// An ordered set of byte keys; the tree object itself is the end position.
struct Set_140D18210
{
    Node_140D18210* pRoot;          // 0x00
};

struct Insert_140D18210
{
    Node_140D18210* pNode;
    bool bInserted;
};

// noalias: these only touch the set and the key they are given, as LTCG saw (it keeps the tail calls below)
__declspec(noalias) void sub_0000000140D1ADE0(Set_140D18210* pSet, const unsigned char* pKey);   // 0x0000000140D1ADE0
__declspec(noalias) void sub_0000000140D1B660(Set_140D18210* pSet, Insert_140D18210* pResult, const unsigned char* pKey);   // 0x0000000140D1B660

struct Sub_140CBD860;
void sub_0000000140D18D70(Sub_140CBD860* pPanel);   // 0x0000000140D18D70
void sub_0000000140D18460(Sub_140CBD860* pPanel);   // 0x0000000140D18460
void sub_0000000140D189C0(Sub_140CBD860* pPanel);   // 0x0000000140D189C0

struct Panel_140D18210
{
    char pad00[0x30];
    Set_140D18210 tSelected;        // 0x30
    char pad38[0x8A - 0x38];
    unsigned char nMode;            // 0x8A
    char pad8B[0x90 - 0x8B];
    void* pView;                    // 0x90
};

inline Node_140D18210* Find_140D18210(Set_140D18210* pSet, unsigned char nKey)
{
    Node_140D18210* pEnd = reinterpret_cast<Node_140D18210*>(pSet);
    Node_140D18210* pBound = pEnd;
    for (Node_140D18210* pNode = pSet->pRoot; pNode;)
    {
        if (!(pNode->nKey < nKey))
        {
            pBound = pNode;
            pNode = pNode->pLeft;
        }
        else
            pNode = pNode->pRight;
    }
    if (pBound == pEnd || nKey < pBound->nKey)
        return pEnd;
    return pBound;
}

// Toggles the key in the selection, then refreshes the view the way its mode needs.
// 0x0000000140D18210
void sub_0000000140D18210(Panel_140D18210* pThis, unsigned char nKey)
{
    if (Find_140D18210(&pThis->tSelected, nKey) != reinterpret_cast<Node_140D18210*>(&pThis->tSelected))
        sub_0000000140D1ADE0(&pThis->tSelected, &nKey);
    else
    {
        Insert_140D18210 tResult;
        sub_0000000140D1B660(&pThis->tSelected, &tResult, &nKey);
    }
    if (!pThis->pView)
        return;
    switch (pThis->nMode)
    {
    case 0:
        sub_0000000140D18D70(reinterpret_cast<Sub_140CBD860*>(pThis));
        break;
    case 1:
        sub_0000000140D18460(reinterpret_cast<Sub_140CBD860*>(pThis));
        break;
    case 2:
        sub_0000000140D189C0(reinterpret_cast<Sub_140CBD860*>(pThis));
        break;
    }
}
