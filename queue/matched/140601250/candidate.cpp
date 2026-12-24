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

struct Record_140601250
{
    int nId;                 // 0x00
    bool bFlag;              // 0x04
    InlineString16 sName;    // 0x08
    Record_140601250();
};

// 0x0000000140601250
Record_140601250::Record_140601250()
    : nId(0), bFlag(false)
{
}
