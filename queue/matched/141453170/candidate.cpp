class String_0000000141453170
{
public:
    String_0000000141453170(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_0000000141453170* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// 0x0000000141453170
String_0000000141453170 sub_0000000141453170()
{
    return String_0000000141453170("base64", 6);
}
