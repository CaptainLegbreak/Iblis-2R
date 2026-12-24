class String_1413E8920
{
public:
    String_1413E8920(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E8920* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_1413E8920
{
    StringPair_1413E8920(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_1413E8920 tFirst;
    String_1413E8920 tSecond;
};

// OID map entry: "1.3.6.1.4.1.311.20.2.2" -> "Microsoft SmartcardLogon".
// 0x00000001413E8920
StringPair_1413E8920 sub_00000001413E8920()
{
    return StringPair_1413E8920("1.3.6.1.4.1.311.20.2.2", 22, "Microsoft SmartcardLogon", 24);
}
