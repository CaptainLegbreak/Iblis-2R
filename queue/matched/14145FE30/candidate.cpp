class String_14145FE30
{
public:
    String_14145FE30(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_14145FE30* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class HashFunction_14145FE30
{
public:
    String_14145FE30 GetName() const;
};

// 0x000000014145FE30
String_14145FE30 HashFunction_14145FE30::GetName() const
{
    return String_14145FE30("SHA-160", 7);
}
