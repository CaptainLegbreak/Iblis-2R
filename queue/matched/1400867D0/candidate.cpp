// Ported from D2R 93847 0x00000001401BE990 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// 0x00000001400867D0  record move constructor
// D2R-only: the move constructor of a 0x108-byte record, written member-wise: a head {name {flag byte, blz::string
// (moved by 0x140075E00), int}, four 0x20-byte move-only handles, a flag byte}, two more handles, a byte and an int.
// Each handle copies a context pointer and an int and takes two owned pointers from the source, clearing them there.
// The nesting is what the original's store order shows: a scalar that ends an inlined sub-object constructor is stored
// before the next handle's 'pFirst = nullptr'.

typedef unsigned long long Size;

struct String_000000014005D040
{
    char* szData;                                    // +0x00
    Size nLength;                                    // +0x08
    Size nCapacity;                                  // +0x10
    char aBuffer[0x10];                              // +0x18

    String_000000014005D040(String_000000014005D040&& tOther);   // 0x000000014005D040
};

struct D2MovableHandleStrc
{
    void* pContext;                                  // +0x00
    void* pFirst;                                    // +0x08
    void* pSecond;                                   // +0x10
    int nValue;                                      // +0x18

    D2MovableHandleStrc(D2MovableHandleStrc&& tOther) : pFirst(nullptr)
    {
        pContext = tOther.pContext;
        nValue = tOther.nValue;
        pSecond = tOther.pSecond;
        pFirst = tOther.pFirst;
        tOther.pSecond = nullptr;
        tOther.pFirst = nullptr;
    }
};

struct D2RecordNameStrc
{
    unsigned char nFlag;                             // +0x00
    String_000000014005D040 tName;                                 // +0x08
    int nValue;                                      // +0x30

    D2RecordNameStrc(D2RecordNameStrc&& tOther) : nFlag(tOther.nFlag), tName(static_cast<String_000000014005D040&&>(tOther.tName)), nValue(tOther.nValue)
    {
    }
};

struct D2RecordHeadStrc
{
    D2RecordNameStrc tName;                          // +0x00
    D2MovableHandleStrc tHandle38;                   // +0x38
    D2MovableHandleStrc tHandle58;                   // +0x58
    D2MovableHandleStrc tHandle78;                   // +0x78
    D2MovableHandleStrc tHandle98;                   // +0x98
    unsigned char nFlagB8;                           // +0xB8

    D2RecordHeadStrc(D2RecordHeadStrc&& tOther)
        : tName(static_cast<D2RecordNameStrc&&>(tOther.tName)),
          tHandle38(static_cast<D2MovableHandleStrc&&>(tOther.tHandle38)), tHandle58(static_cast<D2MovableHandleStrc&&>(tOther.tHandle58)),
          tHandle78(static_cast<D2MovableHandleStrc&&>(tOther.tHandle78)), tHandle98(static_cast<D2MovableHandleStrc&&>(tOther.tHandle98)),
          nFlagB8(tOther.nFlagB8)
    {
    }
};

struct D2MovableRecordStrc
{
    D2RecordHeadStrc tHead;                          // +0x000
    D2MovableHandleStrc tHandleC0;                   // +0x0C0
    D2MovableHandleStrc tHandleE0;                   // +0x0E0
    unsigned char nFlag100;                          // +0x100
    int nValue104;                                   // +0x104

    D2MovableRecordStrc(D2MovableRecordStrc&& tOther);
};

// 0x00000001400867D0
D2MovableRecordStrc::D2MovableRecordStrc(D2MovableRecordStrc&& tOther)
    : tHead(static_cast<D2RecordHeadStrc&&>(tOther.tHead)),
      tHandleC0(static_cast<D2MovableHandleStrc&&>(tOther.tHandleC0)), tHandleE0(static_cast<D2MovableHandleStrc&&>(tOther.tHandleE0)),
      nFlag100(tOther.nFlag100), nValue104(tOther.nValue104)
{
}
