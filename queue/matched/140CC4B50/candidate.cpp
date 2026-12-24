extern "C" int rand();

struct String_1400357E0;
struct Param2_1400648B0 { unsigned long long value; };
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct String_140CC4B50
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_140CC4B50() 
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    String_140CC4B50(const String_140CC4B50& tOther);
    String_140CC4B50& operator=(const String_140CC4B50& tOther)
    {
        (reinterpret_cast<String_1400357E0*>(this))->assign(tOther.pData, { tOther.nSize });
        return *this;
    }
};

struct List_140CC4B50
{
    String_140CC4B50 aEntries[30];          // 0x000
    int nCount;                             // 0x4B0
};

struct Lists_140CC4B50
{
    char unk0x0000[0x0210];
    List_140CC4B50 aLists[8];               // 0x0210

    String_140CC4B50 sub_0000000140CC4B50(unsigned char nKind);
};

// Picks a random entry of the list that belongs to the kind.
// 0x0000000140CC4B50
String_140CC4B50 Lists_140CC4B50::sub_0000000140CC4B50(unsigned char nKind)
{
    String_140CC4B50 tResult;
    switch (nKind)
    {
    case 0:
        tResult = aLists[1].aEntries[rand() % aLists[1].nCount];
        break;
    case 1:
        tResult = aLists[2].aEntries[rand() % aLists[2].nCount];
        break;
    case 2:
        tResult = aLists[4].aEntries[rand() % aLists[4].nCount];
        break;
    case 3:
        tResult = aLists[3].aEntries[rand() % aLists[3].nCount];
        break;
    case 4:
        tResult = aLists[0].aEntries[rand() % aLists[0].nCount];
        break;
    case 5:
        tResult = aLists[6].aEntries[rand() % aLists[6].nCount];
        break;
    case 6:
        tResult = aLists[5].aEntries[rand() % aLists[5].nCount];
        break;
    case 7:
        tResult = aLists[7].aEntries[rand() % aLists[7].nCount];
        break;
    }
    return tResult;
}
