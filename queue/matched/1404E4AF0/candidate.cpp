struct String_1400357E0;

struct View_1400F2880;
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880
struct Storage_14050DEF0;
Storage_14050DEF0* sub_000000014050DEF0(Storage_14050DEF0* pThis, const Storage_14050DEF0* pOther);   // 0x000000014050DEF0

struct String_1400357E0
{
    unsigned char aUnknown00[0xB8];
    unsigned char nState;
    unsigned char aUnknownB9[7];
    unsigned char aMember[8];

    String_1400357E0& sub_00000001404E4AF0(const String_1400357E0& source);
};

// 0x00000001404E4AF0
String_1400357E0& String_1400357E0::sub_00000001404E4AF0(const String_1400357E0& source)
{
    sub_00000001400F2880(this, (const View_1400F2880*)&source);
    nState = source.nState;
    sub_000000014050DEF0((Storage_14050DEF0*)aMember, (const Storage_14050DEF0*)source.aMember);
    return *this;
}
