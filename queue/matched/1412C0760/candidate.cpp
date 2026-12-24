struct String_1412C0760
{
    void* pData;                            // 0x00
    char aRest[0x20];                       // 0x08
};

struct Record_1412C0760
{
    int nId;                                // 0x00
    String_1412C0760 tName;                 // 0x08
    int nValue;                             // 0x30
    unsigned short nFlags;                  // 0x34
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

class Source_1412C0760
{
public:
    Record_1412C0760 GetRecord() const;

    char pad00[0x70];                       // 0x00
    int nId;                                // 0x70
    char pad74[4];                          // 0x74
    const char* pName;                      // 0x78
    unsigned long long nNameLength;         // 0x80
    char pad88[0x18];                       // 0x88
    int nValue;                             // 0xA0
    unsigned short nFlags;                  // 0xA4
};

// 0x00000001412C0760
Record_1412C0760 Source_1412C0760::GetRecord() const
{
    Record_1412C0760 tRecord;
    tRecord.nId = nId;
    sub_000000014005CDB0((String_1400357E0*)&tRecord.tName, (const char*)pName, nNameLength);
    tRecord.nValue = nValue;
    tRecord.nFlags = nFlags;
    return tRecord;
}
