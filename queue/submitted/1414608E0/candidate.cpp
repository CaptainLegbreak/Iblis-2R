class String_1414608E0
{
public:
    String_1414608E0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1414608E0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class HashFunction_1414608E0
{
public:
    String_1414608E0 GetName() const;
};

// 0x00000001414608E0
String_1414608E0 HashFunction_1414608E0::GetName() const
{
    return String_1414608E0("SHA-512-256", 11);
}
