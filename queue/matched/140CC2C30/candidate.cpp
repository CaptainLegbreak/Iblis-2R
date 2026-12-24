#include <cstring>

struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
// iblis: differs the widget and its named child as this panel uses them
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller compares the returned type pointer with each ancestor type
const char* sub_0000000140477C70(unsigned short, void*);   // 0x0000000140477C70
// iblis: differs the text a string id stands for
extern void* g_00000001419018F8;   // 0x00000001419018F8
struct Panel_140607800
{
    void sub_0000000140607800();   // 0x0000000140607800
};
struct String_1400357E0;
struct Param2_1400648B0
{
    unsigned long long value;
};
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// A class's texts in the string tables.
struct ClassEntry_140CC2C30
{
    unsigned int nTitle;                    // 0x00
    unsigned int nDescription;              // 0x04
    unsigned int n08;                       // 0x08
    unsigned int n0C;                       // 0x0C
    unsigned long long a10[2];              // 0x10
    unsigned char nLevel;                   // 0x20
};
struct Node_140CC30C0
{
    Node_140CC30C0* pRoot;                  // 0x00 (the anchor's root; a node's parent)
    Node_140CC30C0* pLeft;                  // 0x08
    Node_140CC30C0* pRight;                 // 0x10
    char pad18[0x08];
    const char* pKey;                       // 0x20
    unsigned long long nKeyLength;          // 0x28
    ClassEntry_140CC2C30 tEntry;            // 0x30
};
// The registry's anchor node (its root at 0, the end of the tree is the anchor itself).
extern Node_140CC30C0 g_0000000141C349D8;   // 0x0000000141C349D8

inline int CompareKeys(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
{
    unsigned long long n = nB >= nA ? nA : nB;
    if (n != 0)
    {
        int nResult = memcmp(pA, pB, n);
        if (nResult != 0)
            return nResult;
    }
    return (int)(nA - nB);
}

struct Panel_140CC2C30
{
    char unk0x00[0x180];
    Widget* pInfo;                          // 0x180
};
struct TextWidget_140CC2C30
{
    char unk0x00[0x88];
    char aText[0x28];                       // 0x88, a string
};

// Finds the named descendant when it is a text widget.
inline TextWidget_140CC2C30* FindText(Widget* pRoot, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pRoot, szName);
    if (pChild)
    {
        WidgetType* pWanted = sub_00000001406063D0();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return reinterpret_cast<TextWidget_140CC2C30*>(pChild);
        }
    }
    return nullptr;
}
inline void SetText(TextWidget_140CC2C30* pWidget, const char* pText)
{
    unsigned long long nLength = *pText ? strlen(pText) : 0;
    (reinterpret_cast<String_1400357E0*>(pWidget->aText))->assign(pText, { nLength });
    reinterpret_cast<Panel_140607800*>(pWidget)->sub_0000000140607800();
}

// Shows the title and the description of the named class.
// 0x0000000140CC2C30
void sub_0000000140CC2C30(Panel_140CC2C30* pPanel, const char* pszName)
{
    unsigned long long nLength = *pszName ? strlen(pszName) : 0;
    Node_140CC30C0* pEnd = &g_0000000141C349D8;
    Node_140CC30C0* pBest = pEnd;
    for (Node_140CC30C0* pNode = pEnd->pRoot; pNode; )
    {
        if (CompareKeys(pNode->pKey, pNode->nKeyLength, pszName, nLength) >= 0)
        {
            pBest = pNode;
            pNode = pNode->pLeft;
        }
        else
            pNode = pNode->pRight;
    }
    if (pBest == pEnd || CompareKeys(pszName, nLength, pBest->pKey, pBest->nKeyLength) < 0)
        return;
    ClassEntry_140CC2C30 tEntry = pBest->tEntry;
    TextWidget_140CC2C30* pTitle = FindText(pPanel->pInfo, "ClassTitle");
    SetText(pTitle, sub_0000000140477C70((unsigned short)tEntry.nTitle, g_00000001419018F8));
    TextWidget_140CC2C30* pDescription = FindText(pPanel->pInfo, "ClassDescription");
    SetText(pDescription, sub_0000000140477C70((unsigned short)tEntry.nDescription, g_00000001419018F8));
}
