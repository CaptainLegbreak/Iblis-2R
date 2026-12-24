// 0x0000000140583CC0  give a name a text record: nothing when one of the 150 records already has it, otherwise the
// first empty record takes the name and slot nSlot's two handles
extern "C" int __cdecl memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);

struct Handle_14089E520
{
    void* pObject;      // 0x00
    void* pControl;     // 0x08
    Handle_14089E520& operator=(const Handle_14089E520& tOther);   // 0x0000000140170660
};

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct String_140583CC0
{
    char* pString;                   // 0x00
    unsigned long long nLength;      // 0x08
    unsigned long long nCapacity;    // 0x10

    String_140583CC0& operator=(const String_140583CC0& tOther)
    {
        if (this != &tOther)
            ((String_1400357E0*)this)->assign(tOther.pString, tOther.nLength);
        return *this;
    }
};

struct View_140583CC0
{
    const char* pText;
    unsigned long long nLength;
};

inline int Compare_140583CC0(const String_140583CC0& tLeft, View_140583CC0 tRight)
{
    unsigned long long nCount = tRight.nLength >= tLeft.nLength ? tLeft.nLength : tRight.nLength;
    if (nCount != 0)
    {
        int nResult = memcmp(tLeft.pString, tRight.pText, nCount);
        if (nResult != 0)
            return nResult;
    }
    return static_cast<int>(tLeft.nLength) - static_cast<int>(tRight.nLength);
}

struct Text_140583CC0
{
    Handle_14089E520 tFirst;         // 0x00
    String_140583CC0 tName;          // 0x10
    char szBuffer[0xA0];             // 0x28
    Handle_14089E520 tSecond;        // 0xC8
};

struct Entry_140583CC0
{
    Handle_14089E520 tSecond;        // 0x00
    Handle_14089E520 tFirst;         // 0x10
    char unk0x20[0x1E8 - 0x20];
};

struct Global_140583CC0
{
    char unk0x00[0x38];
    Text_140583CC0 aTexts[150];      // 0x38
    Entry_140583CC0 aEntries[65];    // 0x7EC8
};
extern Global_140583CC0 g_0000000141D27930; // 0x0000000141D27930

// 0x0000000140583CC0
void sub_0000000140583CC0(const String_140583CC0& tName, int nSlot)
{
    View_140583CC0 tView;
    tView.nLength = tName.nLength;
    tView.pText = tName.pString;
    int i = 0;
    for (;;)
    {
        if (i >= 150)
            return;
        if (Compare_140583CC0(g_0000000141D27930.aTexts[i].tName, tView) == 0)
            return;
        if (g_0000000141D27930.aTexts[i].tName.nLength == 0)
            break;
        ++i;
    }
    g_0000000141D27930.aTexts[i].tFirst = g_0000000141D27930.aEntries[nSlot].tFirst;
    g_0000000141D27930.aTexts[i].tSecond = g_0000000141D27930.aEntries[nSlot].tSecond;
    g_0000000141D27930.aTexts[i].tName = tName;
}
