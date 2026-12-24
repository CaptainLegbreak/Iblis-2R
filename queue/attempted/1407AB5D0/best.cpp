#include <xmmintrin.h>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

extern "C" __declspec(dllimport) unsigned long __stdcall ntohl(unsigned long nValue);

struct Value_1407AB440;
Value_1407AB440* sub_00000001407AB440(Value_1407AB440* p, const Value_1407AB440* q);   // 0x00000001407AB440
void sub_00000001407AB500(Value_1407AB440* p);   // 0x00000001407AB500

// A network address (the layout of Value_1407AB440): none (0), IPv4 (1), IPv6 (2, 16 bytes) or a host name (3, owned
// string).
struct Address_1407AB5D0
{
    unsigned long long nLow;                // 0x00: the IPv4 address, the first IPv6 half or the host name
    unsigned long long nHigh;               // 0x08
    unsigned long long nTag;                // 0x10: the kind in the low half

    unsigned int Kind() const { return (unsigned int)nTag; }

    Address_1407AB5D0()
    {
        _mm_storeu_ps((float*)this, _mm_setzero_ps());
        nTag = 0;
    }
    ~Address_1407AB5D0()
    {
        if (Kind() == 3 && nLow)
            sub_0000000140B3AC60()->Free((void*)nLow);
    }
};

// Whether the address is the IPv4 loopback 127.0.0.1; an IPv6 address is first turned into IPv4 where it maps to one.
// 0x00000001407AB5D0
bool sub_00000001407AB5D0(const Address_1407AB5D0* pAddress)
{
    bool bLoopback = false;
    switch (pAddress->Kind())
    {
    case 0:
        return false;
    case 1:
        return ntohl((unsigned int)pAddress->nLow) == 0x7F000001;
    case 2:
    {
        Address_1407AB5D0 tAddress;
        sub_00000001407AB440((Value_1407AB440*)&tAddress, (const Value_1407AB440*)pAddress);
        sub_00000001407AB500((Value_1407AB440*)&tAddress);
        if (tAddress.Kind() == 1)
            bLoopback = sub_00000001407AB5D0(&tAddress);
        break;
    }
    case 3:
        return false;
    }
    return bLoopback;
}
