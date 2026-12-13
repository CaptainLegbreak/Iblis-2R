class String_141460430
{
public:
    String_141460430(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_141460430* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class HashFunction_141460430
{
public:
    String_141460430 GetName() const;
};

// 0x0000000141460430
String_141460430 HashFunction_141460430::GetName() const
{
    return String_141460430("SHA-384", 7);
}
