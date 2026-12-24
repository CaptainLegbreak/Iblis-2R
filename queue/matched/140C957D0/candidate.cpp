struct Node_140C957D0
{
    char pad00[0x8];
    Node_140C957D0* pLeft;          // 0x08
    Node_140C957D0* pRight;         // 0x10
    char pad18[0x8];
    unsigned char nKey;             // 0x20
};

// An ordered set of byte keys; the tree object itself is the end position.
struct Set_140C957D0
{
    Node_140C957D0* pRoot;          // 0x00
};

struct Insert_140C957D0
{
    Node_140C957D0* pNode;
    bool bInserted;
};

// noalias: these only touch the set and the key they are given, as LTCG saw (it keeps the tail calls below)
__declspec(noalias) void sub_0000000140C98110(Set_140C957D0* pSet, const unsigned char* pKey);   // 0x0000000140C98110
__declspec(noalias) void sub_0000000140C98990(Set_140C957D0* pSet, Insert_140C957D0* pResult, const unsigned char* pKey);   // 0x0000000140C98990

struct Sub_140C42550;
void sub_0000000140C96360(Sub_140C42550* pPanel);   // 0x0000000140C96360
void sub_0000000140C95A20(Sub_140C42550* pPanel);   // 0x0000000140C95A20
void sub_0000000140C95F80(Sub_140C42550* pPanel);   // 0x0000000140C95F80

struct Panel_140C957D0
{
    char pad00[0x30];
    Set_140C957D0 tSelected;        // 0x30
    char pad38[0x8A - 0x38];
    unsigned char nMode;            // 0x8A
    char pad8B[0x90 - 0x8B];
    void* pView;                    // 0x90
};

inline Node_140C957D0* Find_140C957D0(Set_140C957D0* pSet, unsigned char nKey)
{
    Node_140C957D0* pEnd = reinterpret_cast<Node_140C957D0*>(pSet);
    Node_140C957D0* pBound = pEnd;
    for (Node_140C957D0* pNode = pSet->pRoot; pNode;)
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
// 0x0000000140C957D0
void sub_0000000140C957D0(Panel_140C957D0* pThis, unsigned char nKey)
{
    if (Find_140C957D0(&pThis->tSelected, nKey) != reinterpret_cast<Node_140C957D0*>(&pThis->tSelected))
        sub_0000000140C98110(&pThis->tSelected, &nKey);
    else
    {
        Insert_140C957D0 tResult;
        sub_0000000140C98990(&pThis->tSelected, &tResult, &nKey);
    }
    if (!pThis->pView)
        return;
    switch (pThis->nMode)
    {
    case 0:
        sub_0000000140C96360(reinterpret_cast<Sub_140C42550*>(pThis));
        break;
    case 1:
        sub_0000000140C95A20(reinterpret_cast<Sub_140C42550*>(pThis));
        break;
    case 2:
        sub_0000000140C95F80(reinterpret_cast<Sub_140C42550*>(pThis));
        break;
    }
}
