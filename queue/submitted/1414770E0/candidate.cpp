// Builds an object-identifier / algorithm-name pair of small-buffer strings.
class String_00000001407C3580
{
public:
    String_00000001407C3580(const char* szText);
    String_00000001407C3580* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct sub_00000001414770E0_Pair
{
    String_00000001407C3580 tOid;     // 0x00
    String_00000001407C3580 tName;    // 0x20
};

// std::string(const char*, size_t): empty, then assign.
inline void String_Construct(String_00000001407C3580* pString, const char* szText, unsigned long long nLength)
{
    pString->nSize = 0;
    pString->nCapacity = 15;
    pString->aBuffer[0] = 0;
    pString->Assign(szText, nLength);
}

// 0x00000001414770E0
sub_00000001414770E0_Pair* sub_00000001414770E0(sub_00000001414770E0_Pair* pThis)
{
    String_Construct(&pThis->tOid, "1.3.6.1.5.5.7.3.5", 17);
    String_Construct(&pThis->tName, "PKIX.IPsecEndSystem", 19);
    return pThis;
}
