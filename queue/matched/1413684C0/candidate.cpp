struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Unk1413684C0Text
{
    char unk0x00[0x20];
};

struct Unk1413684C0
{
    char unk0x00[0x08];
    const char* pText;                      // 0x08
    unsigned long long nLength;             // 0x10

    Unk1413684C0Text GetText() const;
};

// 0x00000001413684C0
Unk1413684C0Text Unk1413684C0::GetText() const
{
    Unk1413684C0Text tText;
    sub_000000014005CDA0((String_140035890*)&tText, (const char*)pText, nLength);
    return tText;
}
