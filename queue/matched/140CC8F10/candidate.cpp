struct Entry_14005CC30;

// An array of entries that owns its buffer unless its capacity is negative.
struct Array_14005CC30
{
    Entry_14005CC30* pEntries;          // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

// The array's destructor: frees the entries' buffers and its own.
struct Lines_140CC8F10 : Array_14005CC30
{
    Lines_140CC8F10() { pEntries = nullptr; nCount = 0; nCapacity = 0; }
    ~Lines_140CC8F10() { sub_000000014005CC30(this); }
};

struct TextList_1406C6000;
struct List_1406C6000;
void sub_00000001406C6000(List_1406C6000* pThis, const TextList_1406C6000* pLines);   // 0x00000001406C6000
struct Screen_1406C5B80;
void sub_00000001406C6170(Screen_1406C5B80* pScreen, int nMode);   // 0x00000001406C6170

struct Control
{
    char pad000[0x57A];
    bool inactive;                      // 0x57A
};
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0

// Marks a control inactive or active and tells it.
inline void SetInactive_140CC8F10(Control* pControl, bool bInactive)
{
    pControl->inactive = bInactive;
    if (bInactive)
        sub_000000014066E050(pControl);
    else
        sub_000000014066E0F0(pControl);
}

struct Source_140CC8F10
{
    char pad00[0x10];
    unsigned long long nCount;          // 0x10
};

// The source the lines come from.
struct SourceRef_140CC8F10
{
    Source_140CC8F10* pSource;          // 0x00

    void sub_0000000140D173A0(Lines_140CC8F10* pLines, bool* pMode);   // 0x0000000140D173A0
};

// What the refresh hands back (not used here).
struct Result_140CC9460
{
    void* aData[5];
};

struct Panel_140CC8F10
{
    char pad000[0x168];
    SourceRef_140CC8F10 tSource;        // 0x168
    char pad170[0x178 - 0x170];
    List_1406C6000* pList;              // 0x178
    char pad180[0x1A8 - 0x180];
    Control* pSecond;                   // 0x1A8
    Control* pFirst;                    // 0x1B0

    Result_140CC9460 sub_0000000140CC9460();   // 0x0000000140CC9460
    void sub_0000000140CC8F10();
};

// Reloads the list from the source, refreshes, and makes both controls active while the source has fewer than 20
// entries, inactive otherwise.
// 0x0000000140CC8F10
void Panel_140CC8F10::sub_0000000140CC8F10()
{
    if (!pList)
        return;
    Lines_140CC8F10 tLines;
    bool bMode = false;
    tSource.sub_0000000140D173A0(&tLines, &bMode);
    sub_00000001406C6000(pList, reinterpret_cast<TextList_1406C6000*>(&tLines));
    sub_00000001406C6170(reinterpret_cast<Screen_1406C5B80*>(pList), bMode);
    sub_0000000140CC9460();
    if (pFirst && pSecond)
    {
        if (tSource.pSource && tSource.pSource->nCount < 0x14)
        {
            SetInactive_140CC8F10(pFirst, false);
            SetInactive_140CC8F10(pSecond, false);
        }
        else
        {
            SetInactive_140CC8F10(pFirst, true);
            SetInactive_140CC8F10(pSecond, true);
        }
    }
}
