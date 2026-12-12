class String_14145FFF0
{
public:
    String_14145FFF0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_14145FFF0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class HashFunction_14145FFF0
{
public:
    String_14145FFF0 GetName() const;
};

// 0x000000014145FFF0
String_14145FFF0 HashFunction_14145FFF0::GetName() const
{
    return String_14145FFF0("SHA-224", 7);
}
