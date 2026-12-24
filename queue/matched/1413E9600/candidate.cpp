// Botan's OID table: a (name, OID) entry built from a literal and a moved-from OID.
// The name parameter is unused: LTCG propagated the literal into this specialisation.
class String_1413E9600
{
public:
    String_1413E9600(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E9600* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

extern void* g_0000000141727C18[];   // 0x0000000141727C18

template <class T> inline T Exchange_1413E9600(T& value, T newValue)
{
    T old = value;
    value = newValue;
    return old;
}

struct IdVector_1413E9600
{
    unsigned* pFirst;
    unsigned* pLast;
    unsigned* pEnd;
    IdVector_1413E9600(unsigned* pFirst_, unsigned* pLast_, unsigned* pEnd_) : pFirst(pFirst_), pLast(pLast_), pEnd(pEnd_) {}
    // as MSVC 16.9's vector(vector&&): the three pointers are taken with exchange, as constructor arguments
    IdVector_1413E9600(IdVector_1413E9600&& other)
        : IdVector_1413E9600(Exchange_1413E9600(other.pFirst, (unsigned*)nullptr), Exchange_1413E9600(other.pLast, (unsigned*)nullptr),
            Exchange_1413E9600(other.pEnd, (unsigned*)nullptr)) {}
};

struct Oid_1413E9600
{
    void** pVtable;
    IdVector_1413E9600 vId;
};

struct OidEntry_1413E9600
{
    String_1413E9600 sName;
    Oid_1413E9600 oid;
    OidEntry_1413E9600(const char* szName, Oid_1413E9600* pOid);
};

// 0x00000001413E9600
OidEntry_1413E9600::OidEntry_1413E9600(const char* szName, Oid_1413E9600* pOid)
    : sName("GOST-34.10/EMSA1(GOST-R-34.11-94)", 0x21), oid{g_0000000141727C18, static_cast<IdVector_1413E9600&&>(pOid->vId)}
{
}
