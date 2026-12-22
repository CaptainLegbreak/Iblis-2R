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

struct Target_0000000140CB3B10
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140BC5040
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[0x10];
    String_140BC5040(const char* pText, unsigned long long nLength);
    __forceinline ~String_140BC5040()
    {
        if (((unsigned long long)nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
String_140BC5040 sub_0000000140BC5040(int nValue);   // 0x0000000140BC5040

// The ladder the panel shows.
struct LadderKey_140D30700
{
    unsigned long long nId;     // 0x00
    unsigned char aMode[2];     // 0x08
    char pad0A[6];
    bool bHardcore;             // 0x10

    LadderKey_140D30700() : nId(0) { aMode[0] = 0; aMode[1] = 0; bHardcore = false; }
};

struct LadderPanel_140D30700
{
    char pad000[0x168];
    int nRowsPerPage;           // 0x168
    char pad16C[0x1C0 - 0x16C];
    int nPage;                  // 0x1C0
};

struct Registry_140C062C0;
struct Owner_140D2FB90;

Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140D31D40(LadderPanel_140D30700* pPanel, LadderKey_140D30700* pKey);   // 0x0000000140D31D40
unsigned long long sub_0000000140C1D300(void* pLadders, const LadderKey_140D30700* pKey);   // 0x0000000140C1D300
void sub_0000000140D2FB90(Owner_140D2FB90* self);   // 0x0000000140D2FB90
void sub_0000000140D30880(LadderPanel_140D30700* pPanel);   // 0x0000000140D30880
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)
void sub_00000001406770C0(Target_0000000140CB3B10* pTarget);   // 0x00000001406770C0
// iblis: differs its definition is a member function (Panel_1406770C0); the object is passed as this, in rcx
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

__forceinline void SetText_140D30700(Target_0000000140CB3B10* pTarget, const String_140BC5040& tText)
{
    sub_0000000140069E00(pTarget->tName, tText.pData, tText.nSize);
    sub_00000001406770C0(pTarget);
}

__forceinline bool IsA_140D30700(Widget* pWidget, WidgetType* pExpected)
{
    for (WidgetType* pType = pWidget->type(); pType; pType = pType->parent)
    {
        if (pType == pExpected)
            return true;
    }
    return false;
}

__forceinline int PageCount_140D30700(LadderPanel_140D30700* pPanel)
{
    LadderKey_140D30700 tKey;
    sub_0000000140D31D40(pPanel, &tKey);
    unsigned long long nRows = sub_0000000140C1D300((char*)sub_0000000140C062C0() + 0x516430, &tKey);
    if (!nRows)
        return 1;
    return (int)((nRows - 1) / pPanel->nRowsPerPage) + 1;
}

// 0x0000000140D30700
void sub_0000000140D30700(LadderPanel_140D30700* pPanel, int nPage)
{
    int nPages = PageCount_140D30700(pPanel);
    if (nPages < nPage)
        nPage = nPages;
    if (nPage > 0)
    {
        pPanel->nPage = nPage;
        sub_0000000140D2FB90((Owner_140D2FB90*)pPanel);
        sub_0000000140D30880(pPanel);

        Widget* pText = UI_FindDescendantByName((Widget*)pPanel, "PageNumber");
        if (pText && IsA_140D30700(pText, sub_0000000140675C90()))
        {
            Target_0000000140CB3B10* pTarget = (Target_0000000140CB3B10*)pText;
            SetText_140D30700(pTarget, sub_0000000140BC5040(pPanel->nPage));
        }
    }
    else
    {
        sub_0000000140BD1C10("\"LadderPanel\"", 4, "<>", 0, "Received request to jump to ladder page %d", nPage);
    }
}
