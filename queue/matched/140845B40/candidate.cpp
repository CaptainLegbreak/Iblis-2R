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

struct Object_140845B40
{
    Payload_14025E1B0 tPayload;                 // 0x000
    InnerCopy_140845C60 tInner;                   // 0x0B8
    int n150;                               // 0x150
    int n154;                               // 0x154
    int n158;                               // 0x158
    int n15C;                               // 0x15C
    int n160;                               // 0x160
    int n164;                               // 0x164
    int n168;                               // 0x168

    Object_140845B40(const Object_140845B40& other);
};

// Copy constructor: the payload and the inner block through their copies, then seven ints.
// 0x0000000140845B40
Object_140845B40::Object_140845B40(const Object_140845B40& other)
    : tPayload(other.tPayload), tInner(other.tInner),
      n150(other.n150), n154(other.n154), n158(other.n158), n15C(other.n15C),
      n160(other.n160), n164(other.n164), n168(other.n168)
{
}
