class String_00000001413C4B30
{
public:
    String_00000001413C4B30(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_00000001413C4B30* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// 0x00000001413C4B30
String_00000001413C4B30 sub_00000001413C4B30()
{
    return String_00000001413C4B30("base64", 6);
}
