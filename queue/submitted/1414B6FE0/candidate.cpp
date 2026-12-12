class String_00000001414B6FE0
{
public:
    String_00000001414B6FE0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_00000001414B6FE0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class Algorithm_00000001414B6FE0
{
public:
    String_00000001414B6FE0 AlgorithmName() const;
};

// 0x00000001414B6FE0
String_00000001414B6FE0 Algorithm_00000001414B6FE0::AlgorithmName() const
{
    return String_00000001414B6FE0("TLS-PRF", 7);
}
