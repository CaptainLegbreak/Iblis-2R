extern "C" __declspec(dllimport) unsigned long __stdcall ntohl(unsigned long);

#include <string.h>
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// An address: nothing, an IPv4 or IPv6 address, or a name.
struct Value_1407AB440
{
    void* pText;                            // 0x00: the name, or the address itself
    void* p0008;                            // 0x08
    unsigned int nKind;                     // 0x10
    unsigned int n0014;
};
Value_1407AB440* sub_00000001407AB440(Value_1407AB440* p, const Value_1407AB440* q);   // 0x00000001407AB440
struct Object_142A29550;
void sub_00000001407AB500(Object_142A29550* pAddress);   // 0x00000001407AB500
void sub_00000001407AAFB0(const unsigned char* src, char* dst);                        // 0x00000001407AAFB0
int sub_00000001407AB910(char* szBuffer, const char* szFormat, ...);                   // 0x00000001407AB910

// Frees the name of an address that has one.
inline void Release_1407AB6A0(Value_1407AB440* p)
{
    void* const pText = p->pText;
    if (pText)
        sub_0000000140B3AC60()->Free(pText);
}

// Formats a network address as text: "a.b.c.d", an IPv6 address, or a name in braces.
// 0x00000001407AB6A0
char* sub_00000001407AB6A0(char* szOut, const Value_1407AB440* pAddress)
{
    Value_1407AB440 tAddress = {};
    sub_00000001407AB440(&tAddress, pAddress);
    sub_00000001407AB500((Object_142A29550*)&tAddress);
    switch ((int)tAddress.nKind)
    {
    case 0:
        memcpy(szOut, "0.0.0.0", 7);
        szOut[7] = 0;
        return szOut;
    case 1:
    {
        unsigned int nIp = ntohl(*(unsigned int*)&tAddress.pText);
        sub_00000001407AB910(szOut, "%d.%d.%d.%d", nIp >> 24, (nIp >> 16) & 0xFF, (nIp >> 8) & 0xFF, nIp & 0xFF);
        return szOut;
    }
    case 2:
        sub_00000001407AAFB0((const unsigned char*)&tAddress, szOut);
        return szOut;
    default:
        if ((int)tAddress.nKind != 3)
            return szOut;
        break;
    case 3:
        sub_00000001407AB910(szOut, "{%s}", pAddress->pText);
        break;
    }
    Release_1407AB6A0(&tAddress);
    return szOut;
}
