struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// Blizzard's string: text, length, capacity (top bit: the text is in the local buffer), local buffer.
struct TextView_141295590
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[16];                   // 0x18

    TextView_141295590()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    TextView_141295590(const char* szText, unsigned long long nLength)
    {
        sub_000000014005CDB0((String_1400357E0*)this, szText, nLength);
    }
    ~TextView_141295590()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct StringArray_14005CB50
{
    TextView_141295590* pData;              // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10

    StringArray_14005CB50() : pData(nullptr), nSize(0), nCapacity(0) {}
    ~StringArray_14005CB50();   // 0x000000014005CC40
};

void sub_0000000141295590(const TextView_141295590& tText, StringArray_14005CB50* pPieces, const TextView_141295590& tSeparator);   // 0x0000000141295590
int sub_0000000140B4AB70(const char** ppText);   // 0x0000000140B4AB70

// A host and port: kind 2, the host text, and the port (0 when the text has none).
struct Address_1412BF430
{
    int nKind;                          // 0x00
    char a04[4];
    TextView_141295590 tHost;               // 0x08
    int n30;                            // 0x30
    unsigned short nPort;               // 0x34

    Address_1412BF430() : n30(0), nPort(0) {}
};

// Parses "host:port" into an address.
// 0x00000001412BF430
Address_1412BF430 sub_00000001412BF430(const TextView_141295590* pText)
{
    StringArray_14005CB50 tParts;
    sub_0000000141295590(*(const TextView_141295590*)pText, &tParts, *(const TextView_141295590*)(&TextView_141295590(":", 1)));
    TextView_141295590* pParts = tParts.pData;
    Address_1412BF430 tAddress;
    tAddress.nKind = 2;
    ((String_1400357E0*)(&tAddress.tHost))->assign(pParts[0].pData, pParts[0].nSize);
    if (tParts.nSize > 1)
        tAddress.nPort = sub_0000000140B4AB70((const char**)&pParts[1]);
    return tAddress;
}
