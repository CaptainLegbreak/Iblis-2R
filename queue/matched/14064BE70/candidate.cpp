// iblis: std:c++17
extern "C" unsigned long long __cdecl strlen(const char* pText);
#pragma intrinsic(strlen)

struct String_1400357E0;
struct Param2_1400648B0 { unsigned long long value; };
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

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
WidgetType* sub_000000014064B2C0(); // 0x000000014064B2C0

struct Text_14064BE70
{
    char aData[0x30];
    void Assign(const char* szText)
    {
        (reinterpret_cast<String_1400357E0*>(this))->assign(szText, { *szText ? strlen(szText) : 0 });
    }
};
struct Entry_14064BE70
{
    void* pVtbl;        // 0x000
    const char* szName; // 0x008
    char pad010[0x338 - 0x010];
    Text_14064BE70 tPrevious; // 0x338
    Text_14064BE70 tNext;     // 0x368
};
struct Widget_14064BFB0
{
    Widget_14064BFB0* sub_000000014064BFB0(); // 0x000000014064BFB0
};

struct List_14064BE70
{
    char pad00[0x58];
    Widget** ppChildren;          // 0x58
    unsigned long long nChildren; // 0x60
    char pad68[0xD0 - 0x68];
    bool bActive; // 0xD0

    Widget* GetChild(int nIndex) const
    {
        if (nIndex < 0 || (unsigned long long)(unsigned int)nIndex >= nChildren)
            return nullptr;
        return ppChildren[nIndex];
    }
    void Link();
};

inline void Assign_14064BE70(void* pString, const char* szText)
{
    (reinterpret_cast<String_1400357E0*>(pString))->assign(szText, { *szText ? strlen(szText) : 0 });
}

// Links the list's entries in order: each one learns the names of the entries before and after it.
// 0x000000014064BE70
void List_14064BE70::Link()
{
    if (!bActive)
        return;
    Entry_14064BE70* pPrevious = nullptr;
    for (int i = 0; (unsigned long long)i < nChildren; ++i)
    {
        Widget* pChild = GetChild(i);
        if (!pChild)
            continue;
        WidgetType* pExpected = sub_000000014064B2C0();
        WidgetType* pType = pChild->type();
        for (; pType; pType = pType->parent)
        {
            if (pType == pExpected)
                break;
        }
        if (!pType)
            continue;
        Entry_14064BE70* pEntry = reinterpret_cast<Entry_14064BE70*>(reinterpret_cast<Widget_14064BFB0*>(pChild)->sub_000000014064BFB0());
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
