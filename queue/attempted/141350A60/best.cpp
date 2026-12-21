struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
String_140035890* sub_00000001413463A0(void* pAddress, String_140035890* pOut);   // 0x00000001413463A0
// iblis: differs the address type is not needed here; it is passed straight through
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// The network address as returned by value: a type, then the host name.
struct Address_141350A60
{
    int nType;                              // 0x00
    char* pName;                            // 0x08
    unsigned long long nLength;             // 0x10
    long long nCapacity;                    // 0x18, negative: storage not owned
    char aBuffer[16];                       // 0x20
    unsigned int nPort;                     // 0x30
    unsigned int nIpv4;                     // 0x34
};

struct IAddressSource_141350A60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual Address_141350A60* GetAddress(Address_141350A60* pOut);
};

struct Connection_141350A60
{
    char unk0x00[0xB0];
    IAddressSource_141350A60* pSource;      // 0xB0
};

struct Object_141350A60
{
    char unk0x000[0x1E8];
    Connection_141350A60* pConnection;      // 0x1E8
};

// The text of the connection's peer address: an empty literal when there is no connection, an empty string when
// the connection has no address source.
// 0x0000000141350A60
String_140035890* sub_0000000141350A60(Object_141350A60* pThis, String_140035890* pOut)
{
    Connection_141350A60* pConnection = pThis->pConnection;
    if (pConnection)
    {
        IAddressSource_141350A60* pSource = pConnection->pSource;
        if (pSource)
        {
            Address_141350A60 tAddress;
            sub_00000001413463A0(pSource->GetAddress(&tAddress), pOut);
            if (tAddress.nCapacity >= 0)
            {
                char* pName = tAddress.pName;
                sub_0000000140BB4BD0()->Free(pName);
            }
        }
        else
        {
            pOut->nSize = 0;
            pOut->pData = pOut->aBuffer;
            pOut->nCapacity = 0x800000000000000fULL;
            *pOut->pData = 0;
        }
    }
    else
        sub_000000014005CDA0(pOut, g_00000001415F6C40, 0);
    return pOut;
}
