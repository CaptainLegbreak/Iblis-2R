class String_0000000141467FC0
{
public:
    String_0000000141467FC0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_0000000141467FC0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class Algorithm_0000000141467FC0
{
public:
    String_0000000141467FC0 AlgorithmName() const;
};

// 0x0000000141467FC0
String_0000000141467FC0 Algorithm_0000000141467FC0::AlgorithmName() const
{
    return String_0000000141467FC0("Null_RNG", 8);
}
