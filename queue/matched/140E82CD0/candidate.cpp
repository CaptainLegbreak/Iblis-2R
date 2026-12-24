// 0x0000000140E82CD0  copy-constructs a parameter block from another and then applies one extra value to it.

struct Range_140E82CD0
{
    void* pBegin;                   // 0x00
    void* pEnd;                     // 0x08
    Range_140E82CD0(const Range_140E82CD0& other) : pBegin(nullptr), pEnd(nullptr)
    {
        pEnd = other.pEnd;
        pBegin = other.pBegin;
    }
};

struct Point_140E82CD0
{
    float x;                        // 0x00
    float y;                        // 0x04
};

struct Range2_140E82CD0
{
    void* pBegin;                   // 0x00
    void* pEnd;                     // 0x08
};

struct Tail_140EFBE70
{
    void* apData[8];
    Tail_140EFBE70(const Tail_140EFBE70& other);   // 0x0000000140E83400
};

struct Params_140E82CD0
{
    int nKind;                      // 0x00
    Range_140E82CD0 aRanges[4];     // 0x08
    void* pData48;                  // 0x48
    int nValue50;                   // 0x50
    void* pData58;                  // 0x58
    void* pData60;                  // 0x60
    Range2_140E82CD0 tRange68;      // 0x68
    Point_140E82CD0 t78;            // 0x78
    Point_140E82CD0 t80;            // 0x80
    int nValue88;                   // 0x88
    Tail_140EFBE70 tail;            // 0x90

    Params_140E82CD0(const Params_140E82CD0& other, void* pValue);
};

void sub_000000014077DC50(void* pThis, void* pValue);   // 0x000000014077DC50
// iblis: differs the call passes the value in rdx, so it takes two arguments (one unit declares only the first)

// 0x0000000140E82CD0
Params_140E82CD0::Params_140E82CD0(const Params_140E82CD0& other, void* pValue)
    : nKind(other.nKind), aRanges{ other.aRanges[0], other.aRanges[1], other.aRanges[2], other.aRanges[3] },
      pData48(other.pData48), nValue50(other.nValue50), pData58(other.pData58), pData60(other.pData60),
      tRange68(other.tRange68), t78(other.t78), t80(other.t80), nValue88(other.nValue88), tail(other.tail)
{
    sub_000000014077DC50(this, pValue);
}
