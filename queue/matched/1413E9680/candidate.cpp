// Botan's OID table: a (name, OID) entry built from a literal and a moved-from OID.
// The name parameter is unused: LTCG propagated the literal into this specialisation.
class String_1413E9680
{
public:
    String_1413E9680(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E9680* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

extern void* g_0000000141727C18[];   // 0x0000000141727C18

template <class T> inline T Exchange_1413E9680(T& value, T newValue)
{
    T old = value;
    value = newValue;
    return old;
}

struct IdVector_1413E9680
{
    unsigned* pFirst;
    unsigned* pLast;
    unsigned* pEnd;
    IdVector_1413E9680(unsigned* pFirst_, unsigned* pLast_, unsigned* pEnd_) : pFirst(pFirst_), pLast(pLast_), pEnd(pEnd_) {}
    // as MSVC 16.9's vector(vector&&): the three pointers are taken with exchange, as constructor arguments
    IdVector_1413E9680(IdVector_1413E9680&& other)
        : IdVector_1413E9680(Exchange_1413E9680(other.pFirst, (unsigned*)nullptr), Exchange_1413E9680(other.pLast, (unsigned*)nullptr),
            Exchange_1413E9680(other.pEnd, (unsigned*)nullptr)) {}
};

struct Oid_1413E9680
{
    void** pVtable;
    IdVector_1413E9680 vId;
};

struct OidEntry_1413E9680
{
    String_1413E9680 sName;
    Oid_1413E9680 oid;
    OidEntry_1413E9680(const char* szName, Oid_1413E9680* pOid);
};

// 0x00000001413E9680
OidEntry_1413E9680::OidEntry_1413E9680(const char* szName, Oid_1413E9680* pOid)
    : sName("GOST-34.10/EMSA1(SHA-256)", 0x19), oid{g_0000000141727C18, static_cast<IdVector_1413E9680&&>(pOid->vId)}
{
}
