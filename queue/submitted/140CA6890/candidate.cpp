struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Color_140CA6890
{
    float fRed, fGreen, fBlue, fAlpha;
};
struct Widget;
struct WidgetVector
{
    Widget** pData;
    unsigned long long nSize;
    Widget** begin() { return pData; }
    Widget** end() { return pData + nSize; }
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // +0x30
    virtual void OnDeactivate();            // +0x38
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    const char* name;                       // 0x08
    char unk0x10[0x58 - 0x10];
    WidgetVector tChildren;                 // 0x58
    char unk0x68[0xBC - 0x68];
    Color_140CA6890 tColor;                 // 0xBC
    char unk0xCC[4];
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
// iblis: differs the same objects under the type names this unit uses
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename T, WidgetType* (*pfnType)()>
__forceinline T* FindTyped(Widget* pPanel, const char* szName)
{
    if (Widget* pChild = UI_FindDescendantByName(pPanel, szName))
    {
        WidgetType* const pWanted = pfnType();
        { WidgetType* pType = pChild->GetType(); while ( pType)
        {
            if (pType == pWanted)
                return static_cast<T*>(pChild);
             pType = pType->parent;
        } }
    }
    return nullptr;
}
struct Context_1405F7B30;
struct Node_1405F7B30;
Node_1405F7B30* sub_00000001405F7B30(Widget* pParent, Widget* pSource, const char* szName);   // 0x00000001405F7B30
// iblis: differs the third argument is the new widget's name
struct Object_1405F8A90;
struct OwnedVector_1405F89D0;
Object_1405F8A90** sub_00000001405F89D0(OwnedVector_1405F89D0* pVector, Object_1405F8A90** ppWhere);   // 0x00000001405F89D0
int sub_00000001400A5C90(char* szBuffer, const char* szFormat, ...);   // 0x00000001400A5C90
struct GrowArray_1400D6190;
struct IntArray_00000001402206E0;
void* sub_00000001400D6190(GrowArray_1400D6190* pArray, unsigned long long nMinimum);   // 0x00000001400D6190
void sub_00000001402206E0(IntArray_00000001402206E0* pArray, int* pDest);   // 0x00000001402206E0
struct GrowArray_1400D6190
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bBorrowed : 1;

    void Reserve(unsigned long long nMinimum)
    {
        if (nMinimum > nCapacity)
        {
            int* pNew = (int*)sub_00000001400D6190(this, nMinimum);
            sub_00000001402206E0((IntArray_00000001402206E0*)this, pNew);
            pData = pNew;
            bBorrowed = 0;
        }
    }
};
__forceinline bool IsSameName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    unsigned char cRight = (unsigned char)*szRight++;
    int nRight = cRight;
    while (nLeft)
    {
        if (nLeft != nRight)
            return false;
        char cLeft = *szLeft++;
        nLeft = (unsigned char)cLeft;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft == nRight;
}
__forceinline bool RemoveChild(WidgetVector& tChildren, const char* szName)
{
    Widget** const ppEnd = tChildren.end();
    for (Widget** pp = tChildren.begin(); pp != ppEnd; ++pp)
    {
        if (IsSameName((*pp)->name, szName))
        {
            sub_00000001405F89D0(reinterpret_cast<OwnedVector_1405F89D0*>(&tChildren), reinterpret_cast<Object_1405F8A90**>(pp));
            return true;
        }
    }
    return false;
}
__forceinline bool FindChild(WidgetVector& tChildren, const char* szName, Widget** ppFound)
{
    Widget** const ppEnd = tChildren.end();
    for (Widget** pp = tChildren.begin(); pp != ppEnd; ++pp)
    {
        Widget* pChild = *pp;
        if (IsSameName(pChild->name, szName))
        {
            *ppFound = pChild;
            return true;
        }
    }
    return false;
}
__forceinline Widget* FindChild(WidgetVector& tChildren, const char* szName)
{
    Widget* pFound;
    if (FindChild(tChildren, szName, &pFound))
        return pFound;
    return nullptr;
}
struct Panel_140CA6890 : Widget
{
    char unk0x0D0[0x324 - 0xD0];
    Color_140CA6890 m_tNameColor;           // 0x0324
    char unk0x334[0x6CE8 - 0x334];
    GrowArray_1400D6190 m_tIds;             // 0x6CE8

    void OnLoaded();
};

// Gives each of the eight figurines a name label, a click area and a mute icon made from the templates.
// 0x0000000140CA6890
void Panel_140CA6890::OnLoaded()
{
    if (Widget* pName = FindTyped<Widget, sub_00000001406063D0>(this, "NameTemplate"))
    {
        Widget* pClickArea = UI_FindDescendantByName(this, "ClickAreaTemplate");
        Widget* pMuted = UI_FindDescendantByName(this, "MutedTemplate");
        for (int i = 0; i < 8; ++i)
        {
            char szFigurine[0x20];
            sub_00000001400A5C90(szFigurine, "Figurine%d", i + 1);
            if (Widget* pFigurine = FindChild(tChildren, szFigurine))
            {
                sub_00000001405F7B30(pFigurine, pName, "Name");
                if (pClickArea)
                    sub_00000001405F7B30(pFigurine, pClickArea, "ClickArea");
                if (pMuted)
                {
                    sub_00000001405F7B30(pFigurine, pMuted, "Muted");
                    if (Widget* pIcon = UI_FindDescendantByName(pFigurine, "Muted"))
                    {
                        pIcon->SetVisible(false);
                        pIcon->SetEnabled(false);
                    }
                }
            }
        }
        m_tNameColor = pName->tColor;
        RemoveChild(tChildren, "NameTemplate");
        RemoveChild(tChildren, "ClickAreaTemplate");
        RemoveChild(tChildren, "MutedTemplate");
    }
    m_tIds.Reserve(0x40);
}
