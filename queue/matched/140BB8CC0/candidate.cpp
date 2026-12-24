// 0x0000000140BB8CC0  move constructor of a 0x100-byte record

struct Payload_140BB2AB0
{
    void* aData[5];

    Payload_140BB2AB0(const Payload_140BB2AB0& other);   // 0x000000014005D040
};

struct Block_140BB8CC0
{
    void* aData[11];

    Block_140BB8CC0(Block_140BB8CC0&& other);   // 0x0000000140488540
};

struct Owned_140BB8CC0
{
    void* pValue;

    Owned_140BB8CC0(Owned_140BB8CC0&& other) : pValue(other.pValue) { other.pValue = 0; }
};

struct Record_140BB8CC0
{
    void* p00;                      // 0x00
    Owned_140BB8CC0 tOwned;         // 0x08
    void* p10;                      // 0x10
    Payload_140BB2AB0 tPayload;     // 0x18
    bool b40;                       // 0x40
    bool b41;                       // 0x41
    bool b42;                       // 0x42
    bool b43;                       // 0x43
    Block_140BB8CC0 tBlockA;        // 0x48
    Block_140BB8CC0 tBlockB;        // 0xA0
    bool bF8;                       // 0xF8

    Record_140BB8CC0(Record_140BB8CC0&& other);
};

// 0x0000000140BB8CC0
Record_140BB8CC0::Record_140BB8CC0(Record_140BB8CC0&& other)
    : p00(other.p00)
    , tOwned(static_cast<Owned_140BB8CC0&&>(other.tOwned))
    , p10(other.p10)
    , tPayload(other.tPayload)
    , b40(other.b40)
    , b41(other.b41)
    , b42(other.b42)
    , b43(other.b43)
    , tBlockA(static_cast<Block_140BB8CC0&&>(other.tBlockA))
    , tBlockB(static_cast<Block_140BB8CC0&&>(other.tBlockB))
    , bF8(other.bF8)
{
}
