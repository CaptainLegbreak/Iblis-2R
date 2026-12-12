class String_1414606F0
{
public:
    String_1414606F0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1414606F0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class HashFunction_1414606F0
{
public:
    String_1414606F0 GetName() const;
};

// 0x00000001414606F0
String_1414606F0 HashFunction_1414606F0::GetName() const
{
    return String_1414606F0("SHA-512", 7);
}
