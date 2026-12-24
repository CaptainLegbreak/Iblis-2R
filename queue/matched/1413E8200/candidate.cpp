// Builds an object-identifier / algorithm-name pair of small-buffer strings.
class String_00000001407529B0
{
public:
    String_00000001407529B0(const char* szText);
    String_00000001407529B0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct sub_00000001413E8200_Pair
{
    String_00000001407529B0 tOid;     // 0x00
    String_00000001407529B0 tName;    // 0x20
};

// std::string(const char*, size_t): empty, then assign.
inline void String_Construct(String_00000001407529B0* pString, const char* szText, unsigned long long nLength)
{
    pString->nSize = 0;
    pString->nCapacity = 15;
    pString->aBuffer[0] = 0;
    pString->Assign(szText, nLength);
}

// 0x00000001413E8200
sub_00000001413E8200_Pair* sub_00000001413E8200(sub_00000001413E8200_Pair* pThis)
{
    String_Construct(&pThis->tOid, "1.2.840.113549.1.9.2", 20);
    String_Construct(&pThis->tName, "PKCS9.UnstructuredName", 22);
    return pThis;
}
