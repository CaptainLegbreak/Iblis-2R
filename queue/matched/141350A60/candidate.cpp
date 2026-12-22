// iblis: std:c++17
#include <new>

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
struct String_140035890;
void sub_000000014005CDA0(String_140035890*,const char*,unsigned long long); // 0x000000014005CDA0
struct String_0000000140BC1560{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];
String_0000000140BC1560(const char*,...); // 0x0000000140BC1560
};
struct Address_13463A0{unsigned int type;unsigned int pad4;const char*name;unsigned long long length;char pad18[0x18];unsigned int ipv4;unsigned short port;};
// Non-original address formatter tagged representation inferred from distinct four type cases and native network-octet extraction.
// 0x00000001413463A0
static __declspec(noinline) String_140035890*sub_00000001413463A0(Address_13463A0*p,String_140035890*out){switch(p->type){case 1:case 4:sub_000000014005CDA0(out,p->name,p->length);break;case 3:new(out) String_0000000140BC1560("[%s]:%d",p->name,(unsigned int)p->port);break;case 2:{auto ip=p->ipv4;if(!ip&&p->length)new(out) String_0000000140BC1560("%s:%d",p->name,(unsigned int)p->port);else new(out) String_0000000140BC1560("%u.%u.%u.%u:%u",ip&255,(ip>>8)&255,(ip>>16)&255,ip>>24,(unsigned int)p->port);break;}default:sub_000000014005CDA0(out,"[Unknown Type]",14);break;}return out;}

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

struct Text_141350A60
{
    char* pData; unsigned long long nSize; unsigned long long nCapacity; char aBuffer[16];
    Text_141350A60() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000fULL; pData[0] = 0; }
};
inline void Init(String_140035890* p) { p->pData = p->aBuffer; p->nSize = 0; p->nCapacity = 0x800000000000000fULL; p->pData[0] = 0; }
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
            sub_00000001413463A0((Address_13463A0*)pSource->GetAddress(&tAddress), pOut);
            if (tAddress.nCapacity >= 0)
            {
                char* pName = tAddress.pName;
                sub_0000000140BB4BD0()->Free(pName);
            }
        }
        else
        {
            return (String_140035890*)new (pOut) Text_141350A60();
        }
    }
    else
        sub_000000014005CDA0(pOut, g_00000001415F6C40, 0);
    return pOut;
}
