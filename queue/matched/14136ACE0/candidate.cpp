struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};


struct Text_14136ACE0
{
    const char* pData;            // 0x00
    unsigned long long nSize;     // 0x08
    char aRest[0x28 - 0x10];
};

struct OptionalText_14136ACE0
{
    Text_14136ACE0 tText;         // 0x00
    bool bHasValue;               // 0x28

    void CopyFrom(const OptionalText_14136ACE0& other)
    {
        bHasValue = other.bHasValue;
        if (bHasValue)
            sub_000000014005CDA0(reinterpret_cast<String_140035890*>(&tText), other.tText.pData, other.tText.nSize);
    }
};

struct Record_14136ACE0
{
    void* pKey;                   // 0x00
    bool bFlag;                   // 0x08
    char pad9[7];
    Payload_1413832F0 tValue;     // 0x10
    char pad20[0x38 - 0x20];
    Text_14136ACE0 tName;         // 0x38
    OptionalText_14136ACE0 tAlias;   // 0x60

    Record_14136ACE0(const Record_14136ACE0& other);
};

// Copy constructor: the key, flag and value, the name, and the alias when there is one.
// 0x000000014136ACE0
Record_14136ACE0::Record_14136ACE0(const Record_14136ACE0& other)
    : pKey(other.pKey), bFlag(other.bFlag), tValue(other.tValue)
{
    sub_000000014005CDA0(reinterpret_cast<String_140035890*>(&tName), other.tName.pData, other.tName.nSize);
    tAlias.CopyFrom(other.tAlias);
}
