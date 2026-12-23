struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Unk1413608C0Text
{
    char unk0x00[0x20];
};

struct Unk1413608C0
{
    char unk0x00[0x58];
    const char* pText;                      // 0x58
    unsigned long long nLength;             // 0x60

    Unk1413608C0Text GetText() const;
};

// 0x00000001413608C0
Unk1413608C0Text Unk1413608C0::GetText() const
{
    Unk1413608C0Text tText;
    sub_000000014005CDA0((String_140035890*)&tText, (const char*)pText, nLength);
    return tText;
}
