extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
// Botan's OID table: a (name, OID) entry built from a literal and a moved-from OID.
class String_141477BC0
{
public:
    String_141477BC0(const char* szText)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, strlen(szText));
    }
    String_141477BC0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

extern void* g_0000000141814868[];   // 0x0000000141814868

template <class T> inline T Exchange_141477BC0(T& value, T newValue)
{
    T old = value;
    value = newValue;
    return old;
}

struct IdVector_141477BC0
{
    unsigned* pFirst;
    unsigned* pLast;
    unsigned* pEnd;
    IdVector_141477BC0(unsigned* pFirst_, unsigned* pLast_, unsigned* pEnd_) : pFirst(pFirst_), pLast(pLast_), pEnd(pEnd_) {}
    // as MSVC 16.9's vector(vector&&): the three pointers are taken with exchange, as constructor arguments
    IdVector_141477BC0(IdVector_141477BC0&& other)
        : IdVector_141477BC0(Exchange_141477BC0(other.pFirst, (unsigned*)nullptr), Exchange_141477BC0(other.pLast, (unsigned*)nullptr),
            Exchange_141477BC0(other.pEnd, (unsigned*)nullptr)) {}
};

struct Oid_141477BC0
{
    void** pVtable;
    IdVector_141477BC0 vId;
};

struct OidEntry_141477BC0
{
    String_141477BC0 sName;
    Oid_141477BC0 oid;
    OidEntry_141477BC0(const char* szName, Oid_141477BC0* pOid);
};

// 0x0000000141477BC0
OidEntry_141477BC0::OidEntry_141477BC0(const char* szName, Oid_141477BC0* pOid)
    : sName(szName), oid{g_0000000141814868, static_cast<IdVector_141477BC0&&>(pOid->vId)}
{
}
