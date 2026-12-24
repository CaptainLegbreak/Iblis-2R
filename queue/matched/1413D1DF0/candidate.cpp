class String_1413D1DF0
{
public:
    String_1413D1DF0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413D1DF0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class HashFunction_1413D1DF0
{
public:
    String_1413D1DF0 GetName() const;
};

// 0x00000001413D1DF0
String_1413D1DF0 HashFunction_1413D1DF0::GetName() const
{
    return String_1413D1DF0("SHA-384", 7);
}
