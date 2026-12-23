struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Unk140C79ED0Text
{
    char unk0x00[0x20];
};

struct Unk140C79ED0
{
    char unk0x00[0x110];
    const char* pText;                      // 0x110
    unsigned long long nLength;             // 0x118

    Unk140C79ED0Text GetText() const;
};

// 0x0000000140C79ED0
Unk140C79ED0Text Unk140C79ED0::GetText() const
{
    Unk140C79ED0Text tText;
    sub_000000014005CDA0((String_140035890*)&tText, (const char*)pText, nLength);
    return tText;
}
