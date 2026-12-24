struct Settings_077F30
{
    char pad00[0x5C];
    unsigned char n5C;                      // 0x5C
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct D2UIRectStrc
{
    int nX;
    int nY;
    int nWidth;
    int nHeight;
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    bool bFitToParent;                               // 0x52
    char pad53[5];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0x70 - 0x68];
    D2UIRectStrc tRect;                     // 0x70

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667550
// iblis: differs the root and the found child are widgets here
struct View_1406B2F30;
void sub_000000014067F7A0(View_1406B2F30* pView, int nId, bool bForce, bool bNotify);   // 0x000000014067F7A0
// A list that scrolls.
struct ScrollWidget_1406809B0 : Widget
{
    void SetScroll(float fPosition);   // 0x00000001406809B0
};
struct List_140D08B40 : ScrollWidget_1406809B0 {};
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_000000014067EB70();   // 0x000000014067EB70
EnumType_000000014014D5A0* sub_0000000140675C90();   // 0x0000000140675C90
struct Panel_140D08B40 : Widget
{
    char pad80[0x188 - 0x80];
    List_140D08B40* pList;                  // 0x188
    bool m_pressed;                         // 0x190
    char pad191[0x1A0 - 0x191];
    Widget* m_errorMessage;                 // 0x1A0

    void OnLoaded();
};

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename T, EnumType_000000014014D5A0* (*pfnType)()>
__forceinline T* FindTyped(Widget* pPanel, const char* szName)
{
    if (Widget* pChild = UI_FindDescendantByName(pPanel, szName))
    {
        WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return static_cast<T*>(pChild);
        }
    }
    return nullptr;
}

struct AddRow_140D08B40
{
    int& nGaps;                             // 0x00
    Panel_140D08B40* pPanel;                // 0x08
    int& nRows;                             // 0x10
};
struct AddRowData
{
    int* pGaps;                             // 0x00
    Panel_140D08B40* pPanel;                // 0x08
    int* pRows;                             // 0x10
};
AddRow_140D08B40 sub_0000000140D08B40(const int* pFirst, const int* pLast, AddRow_140D08B40 tStep);   // 0x0000000140D08B40
// iblis: differs the step is passed by value, which hands over the address of a copy
extern const int g_00000001416B4E28[2];   // 0x00000001416B4E28
extern const int g_00000001416B4E30[59];   // 0x00000001416B4E30
extern const int g_00000001416B4F20[72];   // 0x00000001416B4F20

// Calls the step for each entry of a table.
template <int N>
__forceinline void ForEach(const int (&aTable)[N], const AddRow_140D08B40& tStep)
{
    sub_0000000140D08B40(aTable, aTable + N, tStep);
}

// Where the list was when the panel was last open.
struct ListPosition
{
    int nSelected = 0;                      // 0x00
    bool b04 = true;                        // 0x04
    float fScroll = 0.0f;                   // 0x08
};
struct Property
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pData;                            // 0x10
};
struct Node
{
    Node* pNext;                            // 0x00
    unsigned long long nKey;                // 0x08
    Property* pValue;                       // 0x10
};
struct PropertyStore
{
    unsigned long long nBucketCount;        // 0x00
    Node** ppBuckets;                       // 0x08

    __forceinline Node* Find(unsigned long long nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        unsigned long long nHash = nKey;
        nHash = (nHash ^ (nHash >> 33)) * 0xFF51AFD7ED558CCDull;
        nHash = (nHash ^ (nHash >> 33)) * 0xC4CEB9FE1A85EC53ull;
        nHash = nHash ^ (nHash >> 33);
        Node** ppSlot = &ppBuckets[nHash & (nBucketCount - 1)];
        for (Node* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
    template <class T>
    __forceinline T Get(unsigned long long nKey) const
    {
        Node* const pNode = Find(nKey);
        return pNode ? *static_cast<const T*>(pNode->pValue->pData) : T();
    }
};
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

// Fills the list with a row for each action, and puts it back where it was.
// 0x0000000140D075D0
void Panel_140D08B40::OnLoaded()
{
    pList = FindTyped<List_140D08B40, sub_000000014067EB70>(this, "BindingsList");
    m_errorMessage = FindTyped<Widget, sub_0000000140675C90>(this, "ErrorMessage");
    if (m_errorMessage)
        m_errorMessage->SetEnabled(false);
    int nRows = 0;
    int nGaps = 0;
    // non-original: the step is put together with pointers and used as the step with references, so that it stays one object
    const AddRowData tData = { &nGaps, this, &nRows };
    const AddRow_140D08B40& tAddRow = reinterpret_cast<const AddRow_140D08B40&>(tData);
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1)
        ForEach(g_00000001416B4E30, tAddRow);
    else
        ForEach(g_00000001416B4F20, tAddRow);
    ForEach(g_00000001416B4E28, tAddRow);
    const ListPosition tPosition = static_cast<const PropertyStore*>(g_0000000141EF6918)->Get<ListPosition>(0x92AD9BE696113006ull);
    pList->SetScroll(tPosition.fScroll);
    sub_000000014067F7A0(reinterpret_cast<View_1406B2F30*>(pList), tPosition.nSelected, true, true);
    m_pressed = tPosition.b04;
}
