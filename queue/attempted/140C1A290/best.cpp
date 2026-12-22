
struct Param2_140069E00 { unsigned long long value; };
struct String_140035890;
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount_p);   // 0x0000000140069E00

struct String_140035890
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10
    char aBuffer[16];             // 0x18

    String_140035890& operator=(const String_140035890& tOther)
    {
        sub_0000000140069E00(this, tOther.pData, Param2_140069E00{ tOther.nSize });
        return *this;
    }
};

template <class T> struct alignas(16) Optional_140C1A290
{
    union
    {
        T tValue;
    };
    bool bHas;

    Optional_140C1A290() : bHas(false) {}
    Optional_140C1A290(const Optional_140C1A290& o) : bHas(false)
    {
        if (o.bHas)
        {
            tValue = o.tValue;
            bHas = true;
        }
    }
    Optional_140C1A290& operator=(Optional_140C1A290&& o)
    {
        if (o.bHas && bHas)
            tValue = o.tValue;
        else if (o.bHas)
        {
            tValue = o.tValue;
            bHas = true;
        }
        else if (bHas)
            bHas = false;
        return *this;
    }
    Optional_140C1A290& operator=(const Optional_140C1A290& o) { return *this = Optional_140C1A290(o); }
};

struct Record_140C1A290
{
    int nId;                                        // 0x00
    String_140035890 tFirst;                        // 0x08
    String_140035890 tSecond;                       // 0x30
    String_140035890 tThird;                        // 0x58
    Optional_140C1A290<long long> tA;                    // 0x80
    Optional_140C1A290<long long> tB;                    // 0x90
    Optional_140C1A290<long long> tC;                    // 0xA0
    Optional_140C1A290<long long> tD;                    // 0xB0
    bool bFlag;                                     // 0xC0

    Record_140C1A290& operator=(const Record_140C1A290& o);
};

// 0x0000000140C1A290
Record_140C1A290& Record_140C1A290::operator=(const Record_140C1A290& o)
{
    nId = o.nId;
    tFirst = o.tFirst;
    tSecond = o.tSecond;
    tThird = o.tThird;
    tA = o.tA;
    tB = o.tB;
    tC = o.tC;
    tD = o.tD;
    bFlag = o.bFlag;
    return *this;
}
