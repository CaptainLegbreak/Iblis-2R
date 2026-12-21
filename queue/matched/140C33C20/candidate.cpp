// 0x0000000140C33C20  move constructor of a 0x100-byte record

struct Payload_140C2D9A0
{
    void* aData[5];

    Payload_140C2D9A0(const Payload_140C2D9A0& other);   // 0x000000014005D060
};

struct Block_140C33C20
{
    void* aData[11];

    Block_140C33C20(Block_140C33C20&& other);   // 0x00000001404D4C60
};

struct Owned_140C33C20
{
    void* pValue;

    Owned_140C33C20(Owned_140C33C20&& other) : pValue(other.pValue) { other.pValue = 0; }
};

struct Record_140C33C20
{
    void* p00;                      // 0x00
    Owned_140C33C20 tOwned;         // 0x08
    void* p10;                      // 0x10
    Payload_140C2D9A0 tPayload;     // 0x18
    bool b40;                       // 0x40
    bool b41;                       // 0x41
    bool b42;                       // 0x42
    bool b43;                       // 0x43
    Block_140C33C20 tBlockA;        // 0x48
    Block_140C33C20 tBlockB;        // 0xA0
    bool bF8;                       // 0xF8

    Record_140C33C20(Record_140C33C20&& other);
};

// 0x0000000140C33C20
Record_140C33C20::Record_140C33C20(Record_140C33C20&& other)
    : p00(other.p00)
    , tOwned(static_cast<Owned_140C33C20&&>(other.tOwned))
    , p10(other.p10)
    , tPayload(other.tPayload)
    , b40(other.b40)
    , b41(other.b41)
    , b42(other.b42)
    , b43(other.b43)
    , tBlockA(static_cast<Block_140C33C20&&>(other.tBlockA))
    , tBlockB(static_cast<Block_140C33C20&&>(other.tBlockB))
    , bF8(other.bF8)
{
}
