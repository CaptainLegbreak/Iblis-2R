struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};


struct Text_1412DC320
{
    const char* pData;            // 0x00
    unsigned long long nSize;     // 0x08
    char aRest[0x28 - 0x10];
};

struct OptionalText_1412DC320
{
    Text_1412DC320 tText;         // 0x00
    bool bHasValue;               // 0x28

    void CopyFrom(const OptionalText_1412DC320& other)
    {
        bHasValue = other.bHasValue;
        if (bHasValue)
            sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(&tText), other.tText.pData, other.tText.nSize);
    }
};

struct Record_1412DC320
{
    void* pKey;                   // 0x00
    bool bFlag;                   // 0x08
    char pad9[7];
    Payload_1412F4B00 tValue;     // 0x10
    char pad20[0x38 - 0x20];
    Text_1412DC320 tName;         // 0x38
    OptionalText_1412DC320 tAlias;   // 0x60

    Record_1412DC320(const Record_1412DC320& other);
};

// Copy constructor: the key, flag and value, the name, and the alias when there is one.
// 0x00000001412DC320
Record_1412DC320::Record_1412DC320(const Record_1412DC320& other)
    : pKey(other.pKey), bFlag(other.bFlag), tValue(other.tValue)
{
    sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(&tName), other.tName.pData, other.tName.nSize);
    tAlias.CopyFrom(other.tAlias);
}
