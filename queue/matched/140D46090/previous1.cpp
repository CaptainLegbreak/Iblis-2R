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
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667550
// iblis: differs the widget and its named child as this panel uses them
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each ancestor type
const char* sub_00000001404C3B50(unsigned short, void*);   // 0x00000001404C3B50
// iblis: differs the text a string id stands for
extern void* g_00000001419F0968;   // 0x00000001419F0968
struct Panel_1406770C0
{
    void sub_00000001406770C0();   // 0x00000001406770C0
};
struct String_140035890;
struct Param2_140069E00
{
    unsigned long long value;
};
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00

// A class's texts in the string tables.
struct ClassEntry_140D46090
{
    unsigned int nTitle;                    // 0x00
    unsigned int nDescription;              // 0x04
    unsigned int n08;                       // 0x08
    unsigned int n0C;                       // 0x0C
    unsigned long long a10[2];              // 0x10
    unsigned char nLevel;                   // 0x20
};
struct Node_140D46520
{
    Node_140D46520* pRoot;                  // 0x00 (the anchor's root; a node's parent)
    Node_140D46520* pLeft;                  // 0x08
    Node_140D46520* pRight;                 // 0x10
    char pad18[0x08];
    const char* pKey;                       // 0x20
    unsigned long long nKeyLength;          // 0x28
    ClassEntry_140D46090 tEntry;            // 0x30
};
// The registry's anchor node (its root at 0, the end of the tree is the anchor itself).
extern Node_140D46520 g_0000000141D23BF8;   // 0x0000000141D23BF8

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

struct Panel_140D46090
{
    char unk0x00[0x180];
    Widget* pInfo;                          // 0x180
};
struct TextWidget_140D46090
{
    char unk0x00[0x88];
    char aText[0x28];                       // 0x88, a string
};

// Finds the named descendant when it is a text widget.
inline TextWidget_140D46090* FindText(Widget* pRoot, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pRoot, szName);
    if (pChild)
    {
        WidgetType* pWanted = sub_0000000140675C90();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return reinterpret_cast<TextWidget_140D46090*>(pChild);
        }
    }
    return nullptr;
}
inline void SetText(TextWidget_140D46090* pWidget, const char* pText)
{
    unsigned long long nLength = *pText ? strlen(pText) : 0;
    sub_0000000140069E00(reinterpret_cast<String_140035890*>(pWidget->aText), pText, { nLength });
    reinterpret_cast<Panel_1406770C0*>(pWidget)->sub_00000001406770C0();
}

// Shows the title and the description of the named class.
// 0x0000000140D46090
void sub_0000000140D46090(Panel_140D46090* pPanel, const char* pszName)
{
    unsigned long long nLength = *pszName ? strlen(pszName) : 0;
    Node_140D46520* pEnd = &g_0000000141D23BF8;
    Node_140D46520* pBest = pEnd;
    for (Node_140D46520* pNode = pEnd->pRoot; pNode; )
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
    ClassEntry_140D46090 tEntry = pBest->tEntry;
    TextWidget_140D46090* pTitle = FindText(pPanel->pInfo, "ClassTitle");
    SetText(pTitle, sub_00000001404C3B50((unsigned short)tEntry.nTitle, g_00000001419F0968));
    TextWidget_140D46090* pDescription = FindText(pPanel->pInfo, "ClassDescription");
    SetText(pDescription, sub_00000001404C3B50((unsigned short)tEntry.nDescription, g_00000001419F0968));
}
