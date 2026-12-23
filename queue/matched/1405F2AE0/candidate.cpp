// 0x00000001405F2AE0  give a name a text record: nothing when one of the 150 records already has it, otherwise the
// first empty record takes the name and slot nSlot's two handles
extern "C" int __cdecl memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);

struct Handle_14090FB40
{
    void* pObject;      // 0x00
    void* pControl;     // 0x08
    Handle_14090FB40& operator=(const Handle_14090FB40& tOther);   // 0x00000001401ADFB0
};

void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength); // 0x0000000140069E00

struct String_1405F2AE0
{
    char* pString;                   // 0x00
    unsigned long long nLength;      // 0x08
    unsigned long long nCapacity;    // 0x10

    String_1405F2AE0& operator=(const String_1405F2AE0& tOther)
    {
        if (this != &tOther)
            sub_0000000140069E00(this, tOther.pString, tOther.nLength);
        return *this;
    }
};

struct View_1405F2AE0
{
    const char* pText;
    unsigned long long nLength;
};

inline int Compare_1405F2AE0(const String_1405F2AE0& tLeft, View_1405F2AE0 tRight)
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

struct Text_1405F2AE0
{
    Handle_14090FB40 tFirst;         // 0x00
    String_1405F2AE0 tName;          // 0x10
    char szBuffer[0xA0];             // 0x28
    Handle_14090FB40 tSecond;        // 0xC8
};

struct Entry_1405F2AE0
{
    Handle_14090FB40 tSecond;        // 0x00
    Handle_14090FB40 tFirst;         // 0x10
    char unk0x20[0x1E8 - 0x20];
};

struct Global_1405F2AE0
{
    char unk0x00[0x38];
    Text_1405F2AE0 aTexts[150];      // 0x38
    Entry_1405F2AE0 aEntries[65];    // 0x7EC8
};
extern char g_0000000141E16BB0[];   // 0x0000000141E16BB0
// iblis: differs the global seen as its typed layout; char[] elsewhere only takes its address

// 0x00000001405F2AE0
void sub_00000001405F2AE0(const String_1405F2AE0& tName, int nSlot)
{
    View_1405F2AE0 tView;
    tView.nLength = tName.nLength;
    tView.pText = tName.pString;
    int i = 0;
    for (;;)
    {
        if (i >= 150)
            return;
        if (Compare_1405F2AE0((*(Global_1405F2AE0*)g_0000000141E16BB0).aTexts[i].tName, tView) == 0)
            return;
        if ((*(Global_1405F2AE0*)g_0000000141E16BB0).aTexts[i].tName.nLength == 0)
            break;
        ++i;
    }
    (*(Global_1405F2AE0*)g_0000000141E16BB0).aTexts[i].tFirst = (*(Global_1405F2AE0*)g_0000000141E16BB0).aEntries[nSlot].tFirst;
    (*(Global_1405F2AE0*)g_0000000141E16BB0).aTexts[i].tSecond = (*(Global_1405F2AE0*)g_0000000141E16BB0).aEntries[nSlot].tSecond;
    (*(Global_1405F2AE0*)g_0000000141E16BB0).aTexts[i].tName = tName;
}
