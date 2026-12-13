class String_141460280
{
public:
    String_141460280(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141460280* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class HashFunction_141460280
{
public:
    String_141460280 GetName() const;
};

// 0x0000000141460280
String_141460280 HashFunction_141460280::GetName() const
{
    return String_141460280("SHA-256", 7);
}
