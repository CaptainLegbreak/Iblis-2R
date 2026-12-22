struct Object_1406683D0;
struct OwnedVector_140668310;
Object_1406683D0** sub_0000000140668310(OwnedVector_140668310* pVector, Object_1406683D0** ppWhere);   // 0x0000000140668310

struct D2Object140D33A80Strc;
void* UI_FindDescendantByName(D2Object140D33A80Strc*, const char*);   // 0x0000000140667550

struct Widget_14067F600;
struct Children_14067F600
{
    Widget_14067F600** pData;               // 0x00
    unsigned long long nCount;              // 0x08
};
struct Widget_14067F600
{
    void* pVtbl;                            // 0x00
    const char* szName;                     // 0x08
    char aUnk010[0x30 - 0x10];
    Widget_14067F600* pParent;              // 0x30
    char aUnk038[0x58 - 0x38];
    Children_14067F600 tChildren;           // 0x58
};
void sub_0000000140667050(Widget_14067F600* pParent, Widget_14067F600* pChild);   // 0x0000000140667050

inline bool IsSameName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    auto value1 = (unsigned char)*szRight++;
    int nRight = value1;
    while (nLeft)
    {
        if (nLeft != nRight)
            return false;
        auto value2 = *szLeft++;
        nLeft = (unsigned char)value2;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft == nRight;
}

struct ScrollView_14067F600
{
    char aUnk000[0x118];
    const char* szContent;                  // 0x118
    unsigned long long nContent;            // 0x120

    void Unwrap(Widget_14067F600* pOwner);
};

// Moves the named content widget out of the owner's "View" back into the owner, then deletes the "View".
// 0x000000014067F600
void ScrollView_14067F600::Unwrap(Widget_14067F600* pOwner)
{
    if (nContent > 0)
    {
        Widget_14067F600* pView = (Widget_14067F600*)UI_FindDescendantByName((D2Object140D33A80Strc*)pOwner, "View");
        Widget_14067F600* pContent = (Widget_14067F600*)UI_FindDescendantByName((D2Object140D33A80Strc*)pView, szContent);
        if (pView != pOwner && pContent)
        {
            for (Widget_14067F600** ppChild = pView->tChildren.pData; ppChild != pView->tChildren.pData + pView->tChildren.nCount; ++ppChild)
            {
                if (*ppChild == pContent)
                {
                    *ppChild = nullptr;
                    sub_0000000140668310((OwnedVector_140668310*)&pView->tChildren, (Object_1406683D0**)ppChild);
                    pContent->pParent = pOwner;
                    if (pOwner)
                        sub_0000000140667050(pOwner, pContent);
                    break;
                }
            }
        }
    }
    Widget_14067F600** ppEnd = pOwner->tChildren.pData + pOwner->tChildren.nCount;
    for (Widget_14067F600** ppChild = pOwner->tChildren.pData; ppChild != ppEnd; ++ppChild)
    {
        if (IsSameName((*ppChild)->szName, "View"))
        {
            sub_0000000140668310((OwnedVector_140668310*)((char*)pOwner + 0x58), (Object_1406683D0**)ppChild);
            return;
        }
    }
}
