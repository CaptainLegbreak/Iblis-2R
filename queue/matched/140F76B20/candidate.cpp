// 0x0000000140F76B20  copy-constructs a parameter block from another and then applies one extra value to it.

struct Range_140F76B20
{
    void* pBegin;                   // 0x00
    void* pEnd;                     // 0x08
    Range_140F76B20(const Range_140F76B20& other) : pBegin(nullptr), pEnd(nullptr)
    {
        pEnd = other.pEnd;
        pBegin = other.pBegin;
    }
};

struct Tail_140F76B20
{
    void* apData[8];
    Tail_140F76B20(const Tail_140F76B20& other);   // 0x0000000140F07550
};

struct Params_140F76B20
{
    int nKind;                      // 0x00
    Range_140F76B20 aRanges[4];     // 0x08
    void* pData48;                  // 0x48
    int nValue50;                   // 0x50
    void* pData58;                  // 0x58
    void* pData60;                  // 0x60
    void* pData68;                  // 0x68
    int nValue70;                   // 0x70
    Tail_140F76B20 tail;            // 0x78

    Params_140F76B20(const Params_140F76B20& other, void* pValue);
};

void sub_0000000140F07AF0(void* pThis, void* pValue);   // 0x0000000140F07AF0
// iblis: differs the call passes the value in rdx, so it takes two arguments (one unit declares only the first)

// 0x0000000140F76B20
Params_140F76B20::Params_140F76B20(const Params_140F76B20& other, void* pValue)
    : nKind(other.nKind), aRanges{ other.aRanges[0], other.aRanges[1], other.aRanges[2], other.aRanges[3] },
      pData48(other.pData48), nValue50(other.nValue50), pData58(other.pData58), pData60(other.pData60),
      pData68(other.pData68), nValue70(other.nValue70), tail(other.tail)
{
    sub_0000000140F07AF0(this, pValue);
}
