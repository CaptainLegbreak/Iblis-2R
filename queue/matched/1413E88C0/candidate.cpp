class String_1413E88C0
{
public:
    String_1413E88C0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_1413E88C0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

struct StringPair_1413E88C0
{
    StringPair_1413E88C0(const char* szFirst, unsigned long long nFirst, const char* szSecond, unsigned long long nSecond)
        : tFirst(szFirst, nFirst), tSecond(szSecond, nSecond)
    {
    }

    String_1413E88C0 tFirst;
    String_1413E88C0 tSecond;
};

// OID map entry: "1.3.6.1.4.1.25258.3.2" -> "Threefish-512/CBC".
// 0x00000001413E88C0
StringPair_1413E88C0 sub_00000001413E88C0()
{
    return StringPair_1413E88C0("1.3.6.1.4.1.25258.3.2", 21, "Threefish-512/CBC", 17);
}
