extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType* type() = 0;
};
WidgetType* sub_00000001406BAA70();   // 0x00000001406BAA70

struct Text_1406BB620
{
    char aData[0x30];
    void Assign(const char* szText)
    {
        sub_0000000140069E00(this, szText, *szText ? strlen(szText) : 0);
    }
};
struct Entry_1406BB620
{
    void* pVtbl;                            // 0x000
    const char* szName;                     // 0x008
    char pad010[0x338 - 0x010];
    Text_1406BB620 tPrevious;               // 0x338
    Text_1406BB620 tNext;                   // 0x368
};
Entry_1406BB620* sub_00000001406BB760(Widget* pWidget);   // 0x00000001406BB760

struct List_1406BB620
{
    char pad00[0x58];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60
    char pad68[0xD0 - 0x68];
    bool bActive;                           // 0xD0

    Widget* GetChild(int nIndex) const
    {
        if (nIndex < 0 || (unsigned long long)(unsigned int)nIndex >= nChildren)
            return nullptr;
        return ppChildren[nIndex];
    }
    void Link();
};

inline void Assign_1406BB620(void* pString, const char* szText)
{
    sub_0000000140069E00(pString, szText, *szText ? strlen(szText) : 0);
}

// Links the list's entries in order: each one learns the names of the entries before and after it.
// 0x00000001406BB620
void List_1406BB620::Link()
{
    if (!bActive)
        return;
    Entry_1406BB620* pPrevious = nullptr;
    for (int i = 0; (unsigned long long)i < nChildren; ++i)
    {
        Widget* pChild = GetChild(i);
        if (!pChild)
            continue;
        WidgetType* pExpected = sub_00000001406BAA70();
        WidgetType* pType = pChild->type();
        for (; pType; pType = pType->parent)
        {
            if (pType == pExpected)
                break;
        }
        if (!pType)
            continue;
        Entry_1406BB620* pEntry = sub_00000001406BB760(pChild);
        if (!pEntry)
            continue;
        if (pPrevious)
        {
            pPrevious->tNext.Assign(pEntry->szName);
            pEntry->tPrevious.Assign(pPrevious->szName);
        }
        pPrevious = pEntry;
    }
}
