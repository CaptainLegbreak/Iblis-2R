
struct Param2_1400648B0 { unsigned long long value; };
struct String_1400357E0;
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount_p);   // 0x00000001400648B0

struct String_1400357E0
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10
    char aBuffer[16];             // 0x18

    String_1400357E0& operator=(const String_1400357E0& tOther)
    {
        sub_00000001400648B0(this, tOther.pData, Param2_1400648B0{ tOther.nSize });
        return *this;
    }
};

template <class T> struct alignas(16) Optional_140B9F5C0
{
    union
    {
        T tValue;
    };
    bool bHas;

    Optional_140B9F5C0() : bHas(false) {}
    Optional_140B9F5C0(const Optional_140B9F5C0& o) : bHas(false)
    {
        if (o.bHas)
        {
            tValue = o.tValue;
            bHas = true;
        }
    }
    Optional_140B9F5C0& operator=(Optional_140B9F5C0&& o)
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
    Optional_140B9F5C0& operator=(const Optional_140B9F5C0& o) { return *this = Optional_140B9F5C0(o); }
};

struct Record_140B9F5C0
{
    int nId;                                        // 0x00
    String_1400357E0 tFirst;                        // 0x08
    String_1400357E0 tSecond;                       // 0x30
    String_1400357E0 tThird;                        // 0x58
    Optional_140B9F5C0<long long> tA;                    // 0x80
    Optional_140B9F5C0<long long> tB;                    // 0x90
    Optional_140B9F5C0<long long> tC;                    // 0xA0
    Optional_140B9F5C0<long long> tD;                    // 0xB0
    bool bFlag;                                     // 0xC0

    Record_140B9F5C0& operator=(const Record_140B9F5C0& o);
};

// 0x0000000140B9F5C0
Record_140B9F5C0& Record_140B9F5C0::operator=(const Record_140B9F5C0& o)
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
