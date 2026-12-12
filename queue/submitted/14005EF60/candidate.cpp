// Constructs an empty string with 16 bytes of inline storage (capacity 15, marked as inline).

struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];
    InlineString16();
};

// 0x000000014005EF60
InlineString16::InlineString16()
    : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
{
    pData[0] = 0;
}
