struct String_000000014005D040
{
    void* aData[2];

    String_000000014005D040(const String_000000014005D040& other);   // 0x000000014005D040
};
struct OptionalByte_14063F3B0
{
    unsigned char nValue;   // 0x00
    bool bHasValue;   // 0x01
    OptionalByte_14063F3B0(const OptionalByte_14063F3B0& other) : bHasValue(other.bHasValue)
    {
        if (bHasValue)
            nValue = other.nValue;
    }
};
struct Record_14063F3B0
{
    String_000000014005D040 tName;   // 0x00
    char unk0x10[0x18];
    int nValue;   // 0x28
    unsigned char nKind;   // 0x2C
    char unk0x2D;
    unsigned short nFlags;   // 0x2E
    OptionalByte_14063F3B0 tOptional;   // 0x30
    char unk0x32[6];
    String_000000014005D040 tText;   // 0x38
    char unk0x48[0x18];
    void* pFirst;   // 0x60
    void* pSecond;   // 0x68
    bool bEnabled;   // 0x70

    Record_14063F3B0(const Record_14063F3B0& other);   // 0x000000014063F3B0
};
// 0x000000014063F3B0
Record_14063F3B0::Record_14063F3B0(const Record_14063F3B0& other)
    : tName(other.tName), nValue(other.nValue), nKind(other.nKind), nFlags(other.nFlags),
      tOptional(other.tOptional), tText(other.tText), pFirst(other.pFirst), pSecond(other.pSecond),
      bEnabled(other.bEnabled)
{
}
