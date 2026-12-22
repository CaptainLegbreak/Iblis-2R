// 0x0000000140F07000  copy-constructs a parameter block from another and then applies one extra value to it.

struct Range_140F07000
{
    void* pBegin;                   // 0x00
    void* pEnd;                     // 0x08
    Range_140F07000(const Range_140F07000& other) : pBegin(nullptr), pEnd(nullptr)
    {
        pEnd = other.pEnd;
        pBegin = other.pBegin;
    }
};

struct Point_140F07000
{
    float x;                        // 0x00
    float y;                        // 0x04
};

struct Range2_140F07000
{
    void* pBegin;                   // 0x00
    void* pEnd;                     // 0x08
};

struct Tail_140F801A0
{
    void* apData[8];
    Tail_140F801A0(const Tail_140F801A0& other);   // 0x0000000140F07730
};

struct Params_140F07000
{
    int nKind;                      // 0x00
    Range_140F07000 aRanges[4];     // 0x08
    void* pData48;                  // 0x48
    int nValue50;                   // 0x50
    void* pData58;                  // 0x58
    void* pData60;                  // 0x60
    Range2_140F07000 tRange68;      // 0x68
    Point_140F07000 t78;            // 0x78
    Point_140F07000 t80;            // 0x80
    int nValue88;                   // 0x88
    Tail_140F801A0 tail;            // 0x90

    Params_140F07000(const Params_140F07000& other, void* pValue);
};

void sub_00000001407EED70(void* pThis, void* pValue);   // 0x00000001407EED70
// iblis: differs the call passes the value in rdx, so it takes two arguments (one unit declares only the first)

// 0x0000000140F07000
Params_140F07000::Params_140F07000(const Params_140F07000& other, void* pValue)
    : nKind(other.nKind), aRanges{ other.aRanges[0], other.aRanges[1], other.aRanges[2], other.aRanges[3] },
      pData48(other.pData48), nValue50(other.nValue50), pData58(other.pData58), pData60(other.pData60),
      tRange68(other.tRange68), t78(other.t78), t80(other.t80), nValue88(other.nValue88), tail(other.tail)
{
    sub_00000001407EED70(this, pValue);
}
