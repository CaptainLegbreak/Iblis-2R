struct Payload_14025E210
{
    char data[0xB8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct String_1404883D0
{
    unsigned char aData[0x98];
};

struct StringView_1404883D0;
String_1404883D0* sub_00000001404883D0(String_1404883D0* pString, const StringView_1404883D0* pSource);   // 0x00000001404883D0

struct InnerCopy_140854430
{
    String_1404883D0 tInner;

    InnerCopy_140854430(const InnerCopy_140854430& other) { sub_00000001404883D0(&tInner, (const StringView_1404883D0*)&other.tInner); }
};

struct Object_140854430
{
    Payload_14025E210 tFirst;       // 0x000
    Payload_14025E210 tSecond;      // 0x0B8
    Payload_14025E210 tThird;       // 0x170
    InnerCopy_140854430 tInner;     // 0x228
    int n2C0;                       // 0x2C0
    int n2C4;                       // 0x2C4
    int n2C8;                       // 0x2C8
    int n2CC;                       // 0x2CC

    Object_140854430(const Object_140854430& other);
};

// Copy constructor: the three payloads and the inner block through their copies, then the four ints.
// 0x0000000140854430
Object_140854430::Object_140854430(const Object_140854430& other)
    : tFirst(other.tFirst), tSecond(other.tSecond), tThird(other.tThird), tInner(other.tInner),
      n2C0(other.n2C0), n2C4(other.n2C4), n2C8(other.n2C8), n2CC(other.n2CC)
{
}
