// The host's IPv4 address: the cached one, or, when none is cached and there is a host text, the text parsed as an
// IPv4 or IPv6 address and normalised; anything else gives the cached value.
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Strict four-component decimal IPv4 parser. Output is published only after all components are valid.
// 0x000000014081C2E0
static __declspec(noinline) int sub_000000014081C2E0(const char* text,unsigned int* result){unsigned char bytes[4];int c=(signed char)*text;unsigned char* part=bytes;int count=0;++text;int active=0;*part=(unsigned char)count;if(!c)return 0;do{if((unsigned int)(c-'0')<=9){int value=*part*10+c-'0';if(value>255)return 0;if(!active){++count;if(count>4)return 0;active=1;}*part=(unsigned char)value;}else{if(c!='.'||!active||count==4)return 0;++part;*part=0;active=0;}c=(signed char)*text++;}while(c);if(count<4)return 0;memcpy(result,bytes,4);return 1;}
int sub_000000014081C380(const char* pText, unsigned char* pResult);   // 0x000000014081C380

struct V6_1413465A0 { unsigned long long nLow, nHigh; };
struct V6Local_1413465A0 { V6Local_1413465A0() {} unsigned long long nLow, nHigh; };

// An address: IPv4 (1), IPv6 (2) or a host name on the heap (3).
struct Address_1413465A0
{
    union
    {
        unsigned int nIPv4;
        V6_1413465A0 tIPv6;
        char* pName;
    };
    int nKind;                              // 0x10

    ~Address_1413465A0()
    {
        if (nKind == 3)
        {
            char* p = pName;
            if (p)
                sub_0000000140BB4BD0()->Free(p);
        }
    }
    bool Parse(const char* pText)
    {
        unsigned int nValue;
        if (sub_000000014081C2E0(pText, &nValue))
        {
            nIPv4 = nValue;
            nKind = 1;
            return true;
        }
        V6Local_1413465A0 tValue;
        if (sub_000000014081C380(pText, (unsigned char*)&tValue))
        {
            nKind = 2;
            tIPv6 = *(V6_1413465A0*)&tValue;
            return true;
        }
        return false;
    }
    void Normalize();   // 0x000000014081C620
    unsigned int IPv4() const { unsigned int n = nIPv4; if (!nKind) n = 0; return n; }
};

struct Host_1413465A0
{
    char pad00[8];
    const char* pText;                      // 0x08
    unsigned long long nLength;             // 0x10
    char pad18[0x18];
    unsigned int nAddress;                  // 0x30

    unsigned int GetAddress();
};

// 0x00000001413465A0
unsigned int Host_1413465A0::GetAddress()
{
    if (nAddress || !nLength)
        return nAddress;
    Address_1413465A0 tAddress = {};
    if (!tAddress.Parse(pText))
        return nAddress;
    tAddress.Normalize();
    return tAddress.IPv4();
}
