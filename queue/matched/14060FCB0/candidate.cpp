struct Object_1405F8A90;
struct OwnedVector_1405F89D0;
Object_1405F8A90** sub_00000001405F89D0(OwnedVector_1405F89D0* pVector, Object_1405F8A90** ppWhere);   // 0x00000001405F89D0

struct D2Object140CB0CD0Strc;
void* UI_FindDescendantByName(D2Object140CB0CD0Strc*, const char*);   // 0x00000001405F7C10
// iblis: differs the same objects under the type names this unit uses

struct Widget_14060FCB0;
struct Widget_14060FCB0;
struct List_pData
{
    Widget_14060FCB0** pData;
    unsigned long long nSize;
    __forceinline Widget_14060FCB0** begin() const { return pData; }
    __forceinline Widget_14060FCB0** end() const { return pData + nSize; }
};
struct Children_14060FCB0
{
    List_pData vpData;
};
struct Widget_14060FCB0
{
    void* pVtbl;                            // 0x00
    const char* szName;                     // 0x08
    char aUnk010[0x30 - 0x10];
    Widget_14060FCB0* pParent;              // 0x30
    char aUnk038[0x58 - 0x38];
    Children_14060FCB0 tChildren;           // 0x58
};
void sub_00000001405F7710(Widget_14060FCB0* pParent, Widget_14060FCB0* pChild);   // 0x00000001405F7710
// iblis: differs the same objects under the type names this unit uses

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

struct ScrollView_14060FCB0
{
    char aUnk000[0x118];
    const char* szContent;                  // 0x118
    unsigned long long nContent;            // 0x120

    void Unwrap(Widget_14060FCB0* pOwner);
};

// Moves the named content widget out of the owner's "View" back into the owner, then deletes the "View".
// 0x000000014060FCB0
void ScrollView_14060FCB0::Unwrap(Widget_14060FCB0* pOwner)
{
    if (nContent > 0)
    {
        Widget_14060FCB0* pView = (Widget_14060FCB0*)UI_FindDescendantByName((D2Object140CB0CD0Strc*)pOwner, "View");
        Widget_14060FCB0* pContent = (Widget_14060FCB0*)UI_FindDescendantByName((D2Object140CB0CD0Strc*)pView, szContent);
        if (pView != pOwner && pContent)
        {
            for (Widget_14060FCB0** ppChild = pView->tChildren.vpData.pData; ppChild != pView->tChildren.vpData.end(); ++ppChild)
            {
                if (*ppChild == pContent)
                {
                    *ppChild = nullptr;
                    sub_00000001405F89D0((OwnedVector_1405F89D0*)&pView->tChildren, (Object_1405F8A90**)ppChild);
                    pContent->pParent = pOwner;
                    if (pOwner)
                        sub_00000001405F7710(pOwner, pContent);
                    break;
                }
            }
        }
    }
    Widget_14060FCB0** ppEnd = pOwner->tChildren.vpData.end();
    for (Widget_14060FCB0** ppChild = pOwner->tChildren.vpData.pData; ppChild != ppEnd; ++ppChild)
    {
        if (IsSameName((*ppChild)->szName, "View"))
        {
            sub_00000001405F89D0((OwnedVector_1405F89D0*)((char*)pOwner + 0x58), (Object_1405F8A90**)ppChild);
            return;
        }
    }
}
