// Botan's OID table: a (name, OID) entry built from a literal and a moved-from OID.
// The name parameter is unused: LTCG propagated the literal into this specialisation.
class String_141477CC0
{
public:
    String_141477CC0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141477CC0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

extern void* g_0000000141814868[];   // 0x0000000141814868

template <class T> inline T Exchange_141477CC0(T& value, T newValue)
{
    T old = value;
    value = newValue;
    return old;
}

struct IdVector_141477CC0
{
    unsigned* pFirst;
    unsigned* pLast;
    unsigned* pEnd;
    IdVector_141477CC0(unsigned* pFirst_, unsigned* pLast_, unsigned* pEnd_) : pFirst(pFirst_), pLast(pLast_), pEnd(pEnd_) {}
    // as MSVC 16.9's vector(vector&&): the three pointers are taken with exchange, as constructor arguments
    IdVector_141477CC0(IdVector_141477CC0&& other)
        : IdVector_141477CC0(Exchange_141477CC0(other.pFirst, (unsigned*)nullptr), Exchange_141477CC0(other.pLast, (unsigned*)nullptr),
            Exchange_141477CC0(other.pEnd, (unsigned*)nullptr)) {}
};

struct Oid_141477CC0
{
    void** pVtable;
    IdVector_141477CC0 vId;
};

struct OidEntry_141477CC0
{
    String_141477CC0 sName;
    Oid_141477CC0 oid;
    OidEntry_141477CC0(const char* szName, Oid_141477CC0* pOid);
};

// 0x0000000141477CC0
OidEntry_141477CC0::OidEntry_141477CC0(const char* szName, Oid_141477CC0* pOid)
    : sName("GOST-34.10/EMSA1(SHA-256)", 0x19), oid{g_0000000141814868, static_cast<IdVector_141477CC0&&>(pOid->vId)}
{
}
