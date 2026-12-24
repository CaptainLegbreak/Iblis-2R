// Botan's OID table: a (name, OID) entry built from a literal and a moved-from OID.
// The name parameter is unused: LTCG propagated the literal into this specialisation.
class String_1413E9700
{
public:
    String_1413E9700(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E9700* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

extern void* g_0000000141727C18[];   // 0x0000000141727C18

template <class T> inline T Exchange_1413E9700(T& value, T newValue)
{
    T old = value;
    value = newValue;
    return old;
}

struct IdVector_1413E9700
{
    unsigned* pFirst;
    unsigned* pLast;
    unsigned* pEnd;
    IdVector_1413E9700(unsigned* pFirst_, unsigned* pLast_, unsigned* pEnd_) : pFirst(pFirst_), pLast(pLast_), pEnd(pEnd_) {}
    // as MSVC 16.9's vector(vector&&): the three pointers are taken with exchange, as constructor arguments
    IdVector_1413E9700(IdVector_1413E9700&& other)
        : IdVector_1413E9700(Exchange_1413E9700(other.pFirst, (unsigned*)nullptr), Exchange_1413E9700(other.pLast, (unsigned*)nullptr),
            Exchange_1413E9700(other.pEnd, (unsigned*)nullptr)) {}
};

struct Oid_1413E9700
{
    void** pVtable;
    IdVector_1413E9700 vId;
};

struct OidEntry_1413E9700
{
    String_1413E9700 sName;
    Oid_1413E9700 oid;
    OidEntry_1413E9700(const char* szName, Oid_1413E9700* pOid);
};

// 0x00000001413E9700
OidEntry_1413E9700::OidEntry_1413E9700(const char* szName, Oid_1413E9700* pOid)
    : sName("PKIX.AuthorityInformationAccess", 0x1f), oid{g_0000000141727C18, static_cast<IdVector_1413E9700&&>(pOid->vId)}
{
}
