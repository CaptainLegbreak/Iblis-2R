// Jumps the ladder panel to a page: clamps the request to the number of pages the current ladder has, stores it,
// refreshes the rows and shows the number in the PageNumber text; a request below 1 is logged instead.
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void SetEnabled(bool bValue) = 0;   // 0x48
    virtual void SetVisible(bool bValue) = 0;   // 0x50
    virtual WidgetType* type() = 0;             // 0x58
};

struct Target_0000000140C373F0
{
    char aUnk00[0x88];
    char tName[1];   // 0x88
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_140B4AD00
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[0x10];
    String_140B4AD00(const char* pText, unsigned long long nLength);
    __forceinline ~String_140B4AD00()
    {
        if (((unsigned long long)nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
String_140B4AD00 sub_0000000140B4AD00(int nValue);   // 0x0000000140B4AD00

// The ladder the panel shows.
struct LadderKey_140CAD8A0
{
    unsigned long long nId;     // 0x00
    unsigned char aMode[2];     // 0x08
    char pad0A[6];
    bool bHardcore;             // 0x10

    LadderKey_140CAD8A0() : nId(0) { aMode[0] = 0; aMode[1] = 0; bHardcore = false; }
};

struct LadderPanel_140CAD8A0
{
    char pad000[0x168];
    int nRowsPerPage;           // 0x168
    char pad16C[0x1C0 - 0x16C];
    int nPage;                  // 0x1C0
};

struct Registry_140B8B7B0;
struct Owner_140CACD30;

Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_0000000140CAEEE0(LadderPanel_140CAD8A0* pPanel, LadderKey_140CAD8A0* pKey);   // 0x0000000140CAEEE0
unsigned long long sub_0000000140BA2630(void* pLadders, const LadderKey_140CAD8A0* pKey);   // 0x0000000140BA2630
void sub_0000000140CACD30(Owner_140CACD30* self);   // 0x0000000140CACD30
void sub_0000000140CADA20(LadderPanel_140CAD8A0* pPanel);   // 0x0000000140CADA20
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)
void sub_0000000140607800(Target_0000000140C373F0* pTarget);   // 0x0000000140607800
// iblis: differs its definition is a member function (Panel_140607800); the object is passed as this, in rcx
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

__forceinline void SetText_140CAD8A0(Target_0000000140C373F0* pTarget, const String_140B4AD00& tText)
{
    sub_00000001400648B0(pTarget->tName, tText.pData, tText.nSize);
    sub_0000000140607800(pTarget);
}

__forceinline bool IsA_140CAD8A0(Widget* pWidget, WidgetType* pExpected)
{
    for (WidgetType* pType = pWidget->type(); pType; pType = pType->parent)
    {
        if (pType == pExpected)
            return true;
    }
    return false;
}

__forceinline int PageCount_140CAD8A0(LadderPanel_140CAD8A0* pPanel)
{
    LadderKey_140CAD8A0 tKey;
    sub_0000000140CAEEE0(pPanel, &tKey);
    unsigned long long nRows = sub_0000000140BA2630((char*)sub_0000000140B8B7B0() + 0x515F60, &tKey);
    if (!nRows)
        return 1;
    return (int)((nRows - 1) / pPanel->nRowsPerPage) + 1;
}

// 0x0000000140CAD8A0
void sub_0000000140CAD8A0(LadderPanel_140CAD8A0* pPanel, int nPage)
{
    int nPages = PageCount_140CAD8A0(pPanel);
    if (nPages < nPage)
        nPage = nPages;
    if (nPage > 0)
    {
        pPanel->nPage = nPage;
        sub_0000000140CACD30((Owner_140CACD30*)pPanel);
        sub_0000000140CADA20(pPanel);

        Widget* pText = UI_FindDescendantByName((Widget*)pPanel, "PageNumber");
        if (pText && IsA_140CAD8A0(pText, sub_00000001406063D0()))
        {
            Target_0000000140C373F0* pTarget = (Target_0000000140C373F0*)pText;
            SetText_140CAD8A0(pTarget, sub_0000000140B4AD00(pPanel->nPage));
        }
    }
    else
    {
        sub_0000000140B57020("\"LadderPanel\"", 4, "<>", 0, "Received request to jump to ladder page %d", nPage);
    }
}
