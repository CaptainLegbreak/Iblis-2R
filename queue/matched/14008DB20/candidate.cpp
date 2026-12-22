// Constructs an empty string with 32 bytes of inline storage (capacity 31, marked as inline).

struct InlineString32
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bInline : 1;
    char aInline[32];
    InlineString32();
};

// 0x000000014008DB20
InlineString32::InlineString32()
    : pData(aInline), nSize(0)
{
    nCapacity = 31;
    pData[0] = 0;
    bInline = 1;
}
