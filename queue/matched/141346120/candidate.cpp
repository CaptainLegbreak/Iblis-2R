struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// Blizzard's string: text, length, capacity (top bit: the text is in the local buffer), local buffer.
struct TextView_14131BB40
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[16];                   // 0x18

    TextView_14131BB40()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    TextView_14131BB40(const char* szText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, szText, nLength);
    }
    ~TextView_14131BB40()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct StringArray_14005CB40
{
    TextView_14131BB40* pData;              // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10

    StringArray_14005CB40() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~StringArray_14005CB40();   // 0x000000014005CC30
};

void sub_000000014131BB40(const TextView_14131BB40& tText, StringArray_14005CB40* pPieces, const TextView_14131BB40& tSeparator);   // 0x000000014131BB40
int sub_0000000140BC4EB0(const char** ppText);   // 0x0000000140BC4EB0

// A host and port: kind 2, the host text, and the port (0 when the text has none).
struct Address_141346120
{
    int nKind;                          // 0x00
    char a04[4];
    TextView_14131BB40 tHost;               // 0x08
    int n30;                            // 0x30
    unsigned short nPort;               // 0x34

    Address_141346120() : n30(0), nPort(0) {}
};

// Parses "host:port" into an address.
// 0x0000000141346120
Address_141346120 sub_0000000141346120(const TextView_14131BB40* pText)
{
    StringArray_14005CB40 tParts;
    sub_000000014131BB40(*(const TextView_14131BB40*)pText, &tParts, *(const TextView_14131BB40*)(&TextView_14131BB40(":", 1)));
    TextView_14131BB40* pParts = tParts.pData;
    Address_141346120 tAddress;
    tAddress.nKind = 2;
    ((String_140035890*)(&tAddress.tHost))->assign(pParts[0].pData, pParts[0].nSize);
    if (tParts.nSize > 1)
        tAddress.nPort = sub_0000000140BC4EB0((const char**)&pParts[1]);
    return tAddress;
}
