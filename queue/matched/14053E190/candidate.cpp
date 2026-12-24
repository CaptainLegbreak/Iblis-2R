struct Payload_14025E1B0
{
    void* aData[0xB8 / 8];

    Payload_14025E1B0(Payload_14025E1B0&& other);   // 0x000000014025D300
};

struct Inner_14053E190
{
    long long nUnknown00;                     // 0x00
    char aUnknown08[0x40];

    void sub_0000000140552790(Inner_14053E190* pOther);   // 0x0000000140552790

    Inner_14053E190(Inner_14053E190&& other) : nUnknown00(1)
    {
        sub_0000000140552790(&other);
    }
};

struct OwnedPair_14053E190
{
    void* pFirst;                             // 0x00
    void* pSecond;                            // 0x08

    OwnedPair_14053E190(OwnedPair_14053E190&& other) : pFirst(other.pFirst), pSecond(other.pSecond)
    {
        other.pFirst = 0;
        other.pSecond = 0;
    }
};

struct Object_14053E190 : Payload_14025E1B0
{
    unsigned char nUnknownB8;                 // 0xB8
    Inner_14053E190 tInner;                   // 0xC0
    OwnedPair_14053E190 tPair;                // 0x108
    int nUnknown118;                          // 0x118
    int nUnknown11C;                          // 0x11C

    Object_14053E190(Object_14053E190&& other);
};

// Move constructor: moves the base, the inner block and the owned pair, and copies the remaining fields.
// 0x000000014053E190
Object_14053E190::Object_14053E190(Object_14053E190&& other)
    : Payload_14025E1B0(static_cast<Payload_14025E1B0&&>(other)),
      nUnknownB8(other.nUnknownB8),
      tInner(static_cast<Inner_14053E190&&>(other.tInner)),
      tPair(static_cast<OwnedPair_14053E190&&>(other.tPair)),
      nUnknown118(other.nUnknown118),
      nUnknown11C(other.nUnknown11C)
{
}
