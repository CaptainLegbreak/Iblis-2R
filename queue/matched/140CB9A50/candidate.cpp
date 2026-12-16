// Constructs two sets of sixteen empty inline strings, each with its count cleared.
struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];
    InlineString16();   // 0x000000014005EF60
};

struct StringSets_140CB9A50
{
    InlineString16 aFirst[16];           // 0x000
    int nFirst;                          // 0x280
    InlineString16 aSecond[16];          // 0x288
    int nSecond;                         // 0x508

    StringSets_140CB9A50();
};

// 0x0000000140CB9A50
StringSets_140CB9A50::StringSets_140CB9A50()
    : nFirst(0), nSecond(0)
{
}
