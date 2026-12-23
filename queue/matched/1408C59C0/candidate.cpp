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

struct Object_1408C59C0
{
    Payload_1402A5F60 tPayload;                 // 0x000
    InnerCopy_1408C5930 tInner;                   // 0x0B8
    int n150;                               // 0x150
    int n154;                               // 0x154
    int n158;                               // 0x158
    int n15C;                               // 0x15C
    int n160;                               // 0x160
    int n164;                               // 0x164
    int n168;                               // 0x168

    Object_1408C59C0(const Object_1408C59C0& other);
};

// Copy constructor: the payload and the inner block through their copies, then seven ints.
// 0x00000001408C59C0
Object_1408C59C0::Object_1408C59C0(const Object_1408C59C0& other)
    : tPayload(other.tPayload), tInner(other.tInner),
      n150(other.n150), n154(other.n154), n158(other.n158), n15C(other.n15C),
      n160(other.n160), n164(other.n164), n168(other.n168)
{
}
