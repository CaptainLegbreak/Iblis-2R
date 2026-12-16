class String_1414773E0
{
public:
    String_1414773E0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1414773E0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_1414773E0
{
    StringPair_1414773E0(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_1414773E0 tFirst;
    String_1414773E0 tSecond;
};

// OID map entry: "2.16.840.1.113730.1.13" -> "Certificate Comment".
// 0x00000001414773E0
StringPair_1414773E0 sub_00000001414773E0()
{
    return StringPair_1414773E0("2.16.840.1.113730.1.13", 22, "Certificate Comment", 19);
}
