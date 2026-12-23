struct Payload_1402A5F60
{
    char data[0xB8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct String_1404D4AF0
{
    unsigned char aData[0x98];
};

struct StringView_1404D4AF0;
String_1404D4AF0* sub_00000001404D4AF0(String_1404D4AF0* pString, const StringView_1404D4AF0* pSource);   // 0x00000001404D4AF0

struct InnerCopy_1408C5930
{
    String_1404D4AF0 tInner;

    InnerCopy_1408C5930(const InnerCopy_1408C5930& other) { sub_00000001404D4AF0(&tInner, (const StringView_1404D4AF0*)&other.tInner); }
};

struct Object_1408C5930
{
    Payload_1402A5F60 tFirst;       // 0x000
    Payload_1402A5F60 tSecond;      // 0x0B8
    Payload_1402A5F60 tThird;       // 0x170
    InnerCopy_1408C5930 tInner;     // 0x228
    int n2C0;                       // 0x2C0
    int n2C4;                       // 0x2C4
    int n2C8;                       // 0x2C8
    int n2CC;                       // 0x2CC

    Object_1408C5930(const Object_1408C5930& other);
};

// Copy constructor: the three payloads and the inner block through their copies, then the four ints.
// 0x00000001408C5930
Object_1408C5930::Object_1408C5930(const Object_1408C5930& other)
    : tFirst(other.tFirst), tSecond(other.tSecond), tThird(other.tThird), tInner(other.tInner),
      n2C0(other.n2C0), n2C4(other.n2C4), n2C8(other.n2C8), n2CC(other.n2CC)
{
}
