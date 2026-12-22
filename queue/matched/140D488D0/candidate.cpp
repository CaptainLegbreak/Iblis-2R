extern "C" int rand();

struct String_140035890;
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount);   // 0x0000000140069E00

struct String_140D488D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_140D488D0() 
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    String_140D488D0(const String_140D488D0& tOther);
    String_140D488D0& operator=(const String_140D488D0& tOther)
    {
        sub_0000000140069E00(reinterpret_cast<String_140035890*>(this), tOther.pData, { tOther.nSize });
        return *this;
    }
};

struct List_140D488D0
{
    String_140D488D0 aEntries[30];          // 0x000
    int nCount;                             // 0x4B0
};

struct Lists_140D488D0
{
    char unk0x0000[0x0210];
    List_140D488D0 aLists[8];               // 0x0210

    String_140D488D0 sub_0000000140D488D0(unsigned char nKind);
};

// Picks a random entry of the list that belongs to the kind.
// 0x0000000140D488D0
String_140D488D0 Lists_140D488D0::sub_0000000140D488D0(unsigned char nKind)
{
    String_140D488D0 tResult;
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
