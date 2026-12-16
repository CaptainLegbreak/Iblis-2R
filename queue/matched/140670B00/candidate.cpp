// Constructs a record with a zero id, a cleared flag and an empty inline string.
struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];
    InlineString16()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 15 | 0x8000000000000000ull;
        pData[0] = 0;
    }
};

struct Record_140670B00
{
    int nId;                 // 0x00
    bool bFlag;              // 0x04
    InlineString16 sName;    // 0x08
    Record_140670B00();
};

// 0x0000000140670B00
Record_140670B00::Record_140670B00()
    : nId(0), bFlag(false)
{
}
