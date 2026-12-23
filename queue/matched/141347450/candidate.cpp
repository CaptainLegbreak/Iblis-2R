struct String_141347450
{
    void* pData;                            // 0x00
    char aRest[0x20];                       // 0x08
};

struct Record_141347450
{
    int nId;                                // 0x00
    String_141347450 tName;                 // 0x08
    int nValue;                             // 0x30
    unsigned short nFlags;                  // 0x34
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

class Source_141347450
{
public:
    Record_141347450 GetRecord() const;

    char pad00[0x70];                       // 0x00
    int nId;                                // 0x70
    char pad74[4];                          // 0x74
    const char* pName;                      // 0x78
    unsigned long long nNameLength;         // 0x80
    char pad88[0x18];                       // 0x88
    int nValue;                             // 0xA0
    unsigned short nFlags;                  // 0xA4
};

// 0x0000000141347450
Record_141347450 Source_141347450::GetRecord() const
{
    Record_141347450 tRecord;
    tRecord.nId = nId;
    sub_000000014005CDA0((String_140035890*)&tRecord.tName, (const char*)pName, nNameLength);
    tRecord.nValue = nValue;
    tRecord.nFlags = nFlags;
    return tRecord;
}
