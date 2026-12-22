#include <intrin.h>
// Takes the next result of an address lookup and copies it into the portable form.
template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
struct SockAddrIn_140BD0110
{
    unsigned short nFamily;                 // 0x00
    unsigned short nPort;                   // 0x02
    unsigned int nAddress;                  // 0x04
    unsigned short aAddress6[8];            // 0x08
    unsigned int nScope;                    // 0x18
};
struct AddrInfo_140BD0110
{
    int nFlags;                             // 0x00
    int nFamily;                            // 0x04
    int nSocketType;                        // 0x08
    int nProtocol;                          // 0x0C
    unsigned long long nLength;             // 0x10
    unsigned long long nName;               // 0x18
    SockAddrIn_140BD0110* pAddress;         // 0x20
    AddrInfo_140BD0110* pNext;              // 0x28
};
struct Address_140BD0110
{
    int nFamily;                            // 0x00
    unsigned int nPort;                     // 0x04
    unsigned int nAddress;                  // 0x08
    unsigned short aAddress6[8];            // 0x0C
    unsigned int nScope;                    // 0x1C
    unsigned int aRest[20];                 // 0x20
};
struct Entry_140BD0110
{
    int nFlags;                             // 0x00
    int nFamily;                            // 0x04
    int nSocketType;                        // 0x08
    int nProtocol;                          // 0x0C
    unsigned long long nName;               // 0x10
    Address_140BD0110 tAddress;             // 0x18
};
struct Lookup_140BD0110
{
    void* p00;                              // 0x00
    AddrInfo_140BD0110* pNext;              // 0x08
};
extern "C" unsigned short _byteswap_ushort(unsigned short);
extern "C" unsigned long _byteswap_ulong(unsigned long);
#pragma intrinsic(_byteswap_ushort, _byteswap_ulong)
static __forceinline int FamilyFromNative(int nNative)
{
    struct
    {
        int n;
    } t;
    t.n = nNative;
    if (t.n == 2)
        return 2;
    if (t.n == 23)
        return 3;
    if (t.n == 1)
        return 1;
    return t.n == 0 ? 0 : -1;
}
static __forceinline int TypeFromNative(int n)
{
    if (n != 0)
    {
        if (n == 1)
            return 0;
        if (n == 2)
            return 1;
        return n == 3 ? 2 : -1;
    }
    return -1;
}
static __forceinline int ProtocolFromNative(int n)
{
    if (n == 6)
        return 0;
    if (n == 17)
        return 1;
    if (n == 0)
        return 2;
    if (n == 1)
        return 3;
    return n == 255 ? 4 : -1;
}
static __forceinline Address_140BD0110 AddressFromNative(const SockAddrIn_140BD0110* p)
{
    Address_140BD0110 t;
    if (Hold2(p->nFamily == 2))
    {
        t.nPort = _byteswap_ushort(p->nPort);
        t.nAddress = p->nAddress;
        t.nFamily = 2;
    }
    else if (p->nFamily == 23)
    {
        t.nPort = _byteswap_ushort(p->nPort);
        t.nAddress = _byteswap_ulong(p->nAddress);
        t.nScope = _byteswap_ulong(p->nScope);
        t.aAddress6[0] = p->aAddress6[0];
        t.aAddress6[1] = p->aAddress6[1];
        t.aAddress6[2] = p->aAddress6[2];
        t.aAddress6[3] = p->aAddress6[3];
        t.aAddress6[4] = p->aAddress6[4];
        t.aAddress6[5] = p->aAddress6[5];
        t.aAddress6[6] = p->aAddress6[6];
        t.aAddress6[7] = p->aAddress6[7];
        t.nFamily = 3;
    }
    else if (p->nFamily == 1)
    {
        t.nFamily = 1;
    }
    else
    {
        t.nFamily = p->nFamily == 0 ? 0 : -1;
    }
    return t;
}

// 0x0000000140BD0110
bool sub_0000000140BD0110(Lookup_140BD0110* pLookup, Entry_140BD0110* pEntry)
{
    union
    {
        const AddrInfo_140BD0110* p;
        unsigned long long n;
    };
    p = pLookup->pNext;
    if (!p)
        return false;
    pLookup->pNext = p->pNext;
    const int nFamily = FamilyFromNative(p->nFamily);
    pEntry->nFlags = 0;
    pEntry->nFamily = nFamily;
    pEntry->nSocketType = TypeFromNative(p->nSocketType);
    pEntry->nProtocol = ProtocolFromNative(p->nProtocol);
    pEntry->nName = p->nName;
    pEntry->tAddress = AddressFromNative(p->pAddress);
    return true;
}
