struct String_140035890;

struct View_140111C30;
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30
struct Storage_14057C900;
Storage_14057C900* sub_000000014057C900(Storage_14057C900* pThis, const Storage_14057C900* pOther);   // 0x000000014057C900

struct String_140035890
{
    unsigned char aUnknown00[0xB8];
    unsigned char nState;
    unsigned char aUnknownB9[7];
    unsigned char aMember[8];

    String_140035890& sub_00000001405533A0(const String_140035890& source);
};

// 0x00000001405533A0
String_140035890& String_140035890::sub_00000001405533A0(const String_140035890& source)
{
    sub_0000000140111C30(this, (const View_140111C30*)&source);
    nState = source.nState;
    sub_000000014057C900((Storage_14057C900*)aMember, (const Storage_14057C900*)source.aMember);
    return *this;
}
