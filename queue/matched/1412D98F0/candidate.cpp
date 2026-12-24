struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Unk1412D98F0Text
{
    char unk0x00[0x20];
};

struct Unk1412D98F0
{
    char unk0x00[0x08];
    const char* pText;                      // 0x08
    unsigned long long nLength;             // 0x10

    Unk1412D98F0Text GetText() const;
};

// 0x00000001412D98F0
Unk1412D98F0Text Unk1412D98F0::GetText() const
{
    Unk1412D98F0Text tText;
    sub_000000014005CDB0((String_1400357E0*)&tText, (const char*)pText, nLength);
    return tText;
}
