struct Entry_14005CC40;

// An array of entries that owns its buffer unless its capacity is negative.
struct Array_14005CC40
{
    Entry_14005CC40* pEntries;          // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

// The array's destructor: frees the entries' buffers and its own.
struct Lines_140C4DD00 : Array_14005CC40
{
    Lines_140C4DD00() { pEntries = nullptr; nCount = 0; nCapacity = 0; }
    ~Lines_140C4DD00() { sub_000000014005CC40(this); }
};

struct TextList_140656720;
struct List_140656720;
void sub_0000000140656720(List_140656720* pThis, const TextList_140656720* pLines);   // 0x0000000140656720
struct Screen_1406562A0;
void sub_0000000140656890(Screen_1406562A0* pScreen, int nMode);   // 0x0000000140656890

struct Control
{
    char pad000[0x57A];
    bool inactive;                      // 0x57A
};
void sub_00000001405FE710(Control* pControl);   // 0x00000001405FE710
void sub_00000001405FE7B0(Control* pControl);   // 0x00000001405FE7B0

// Marks a control inactive or active and tells it.
inline void SetInactive_140C4DD00(Control* pControl, bool bInactive)
{
    pControl->inactive = bInactive;
    if (bInactive)
        sub_00000001405FE710(pControl);
    else
        sub_00000001405FE7B0(pControl);
}

struct Source_140C4DD00
{
    char pad00[0x10];
    unsigned long long nCount;          // 0x10
};

// The source the lines come from.
struct SourceRef_140C4DD00
{
    Source_140C4DD00* pSource;          // 0x00

    void sub_0000000140C94960(Lines_140C4DD00* pLines, bool* pMode);   // 0x0000000140C94960
};

// What the refresh hands back (not used here).
struct Result_140C4E250
{
    void* aData[5];
};

struct Panel_140C4DD00
{
    char pad000[0x168];
    SourceRef_140C4DD00 tSource;        // 0x168
    char pad170[0x178 - 0x170];
    List_140656720* pList;              // 0x178
    char pad180[0x1A8 - 0x180];
    Control* pSecond;                   // 0x1A8
    Control* pFirst;                    // 0x1B0

    Result_140C4E250 sub_0000000140C4E250();   // 0x0000000140C4E250
    void sub_0000000140C4DD00();
};

// Reloads the list from the source, refreshes, and makes both controls active while the source has fewer than 20
// entries, inactive otherwise.
// 0x0000000140C4DD00
void Panel_140C4DD00::sub_0000000140C4DD00()
{
    if (!pList)
        return;
    Lines_140C4DD00 tLines;
    bool bMode = false;
    tSource.sub_0000000140C94960(&tLines, &bMode);
    sub_0000000140656720(pList, reinterpret_cast<TextList_140656720*>(&tLines));
    sub_0000000140656890(reinterpret_cast<Screen_1406562A0*>(pList), bMode);
    sub_0000000140C4E250();
    if (pFirst && pSecond)
    {
        if (tSource.pSource && tSource.pSource->nCount < 0x14)
        {
            SetInactive_140C4DD00(pFirst, false);
            SetInactive_140C4DD00(pSecond, false);
        }
        else
        {
            SetInactive_140C4DD00(pFirst, true);
            SetInactive_140C4DD00(pSecond, true);
        }
    }
}
