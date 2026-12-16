struct Payload_1402A5F00
{
    char data[0xB8];

    Payload_1402A5F00(const Payload_1402A5F00& other);   // 0x00000001402A5050
};

struct Inner_1405A24B0
{
    unsigned char aData[0x98];
};

void sub_00000001404D4A20(Inner_1405A24B0* pDst, const Inner_1405A24B0* pSrc);   // 0x00000001404D4A20

struct InnerCopy_1408B70E0
{
    Inner_1405A24B0 tInner;

    InnerCopy_1408B70E0(const InnerCopy_1408B70E0& other) { sub_00000001404D4A20(&tInner, &other.tInner); }
};

struct Object_1408B70E0
{
    Payload_1402A5F00 tFirst;       // 0x000
    Payload_1402A5F00 tSecond;      // 0x0B8
    Payload_1402A5F00 tThird;       // 0x170
    InnerCopy_1408B70E0 tInner;     // 0x228
    int n2C0;                       // 0x2C0
    int n2C4;                       // 0x2C4
    int n2C8;                       // 0x2C8
    int n2CC;                       // 0x2CC

    Object_1408B70E0(const Object_1408B70E0& other);
};

// Copy constructor: the three payloads and the inner block through their copies, then the four ints.
// 0x00000001408B70E0
Object_1408B70E0::Object_1408B70E0(const Object_1408B70E0& other)
    : tFirst(other.tFirst), tSecond(other.tSecond), tThird(other.tThird), tInner(other.tInner),
      n2C0(other.n2C0), n2C4(other.n2C4), n2C8(other.n2C8), n2CC(other.n2CC)
{
}
