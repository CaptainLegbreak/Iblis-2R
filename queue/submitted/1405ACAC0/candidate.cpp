struct Payload_1402A5F00
{
    void* aData[0xB8 / 8];

    Payload_1402A5F00(Payload_1402A5F00&& other);   // 0x00000001402A5050
};

struct Inner_1405ACAC0
{
    long long nUnknown00;                     // 0x00
    char aUnknown08[0x40];

    void sub_00000001405C1200(Inner_1405ACAC0* pOther);   // 0x00000001405C1200

    Inner_1405ACAC0(Inner_1405ACAC0&& other) : nUnknown00(1)
    {
        sub_00000001405C1200(&other);
    }
};

struct OwnedPair_1405ACAC0
{
    void* pFirst;                             // 0x00
    void* pSecond;                            // 0x08

    OwnedPair_1405ACAC0(OwnedPair_1405ACAC0&& other) : pFirst(other.pFirst), pSecond(other.pSecond)
    {
        other.pFirst = 0;
        other.pSecond = 0;
    }
};

struct Object_1405ACAC0 : Payload_1402A5F00
{
    unsigned char nUnknownB8;                 // 0xB8
    Inner_1405ACAC0 tInner;                   // 0xC0
    OwnedPair_1405ACAC0 tPair;                // 0x108
    int nUnknown118;                          // 0x118
    int nUnknown11C;                          // 0x11C

    Object_1405ACAC0(Object_1405ACAC0&& other);
};

// Move constructor: moves the base, the inner block and the owned pair, and copies the remaining fields.
// 0x00000001405ACAC0
Object_1405ACAC0::Object_1405ACAC0(Object_1405ACAC0&& other)
    : Payload_1402A5F00(static_cast<Payload_1402A5F00&&>(other)),
      nUnknownB8(other.nUnknownB8),
      tInner(static_cast<Inner_1405ACAC0&&>(other.tInner)),
      tPair(static_cast<OwnedPair_1405ACAC0&&>(other.tPair)),
      nUnknown118(other.nUnknown118),
      nUnknown11C(other.nUnknown11C)
{
}
