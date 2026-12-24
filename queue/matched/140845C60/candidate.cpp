struct Payload_14025E1B0
{
    char data[0xB8];

    Payload_14025E1B0(const Payload_14025E1B0& other);   // 0x000000014025D300
};

struct Inner_140533B80
{
    unsigned char aData[0x98];
};

void sub_0000000140488300(Inner_140533B80* pDst, const Inner_140533B80* pSrc);   // 0x0000000140488300

struct InnerCopy_140845C60
{
    Inner_140533B80 tInner;

    InnerCopy_140845C60(const InnerCopy_140845C60& other) { sub_0000000140488300(&tInner, &other.tInner); }
};

struct Object_140845C60
{
    Payload_14025E1B0 tFirst;       // 0x000
    Payload_14025E1B0 tSecond;      // 0x0B8
    Payload_14025E1B0 tThird;       // 0x170
    InnerCopy_140845C60 tInner;     // 0x228
    int n2C0;                       // 0x2C0
    int n2C4;                       // 0x2C4
    int n2C8;                       // 0x2C8
    int n2CC;                       // 0x2CC

    Object_140845C60(const Object_140845C60& other);
};

// Copy constructor: the three payloads and the inner block through their copies, then the four ints.
// 0x0000000140845C60
Object_140845C60::Object_140845C60(const Object_140845C60& other)
    : tFirst(other.tFirst), tSecond(other.tSecond), tThird(other.tThird), tInner(other.tInner),
      n2C0(other.n2C0), n2C4(other.n2C4), n2C8(other.n2C8), n2CC(other.n2CC)
{
}
