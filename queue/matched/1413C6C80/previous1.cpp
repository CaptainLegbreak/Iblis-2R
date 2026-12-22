struct LogMessage
{
    LogMessage(int nLevel, const char* szFile, int nLine);
    ~LogMessage();
    LogMessage& operator<<(const char* szText);
    char aData[0x30];
};

struct LogFinisher
{
    void operator=(LogMessage& tMessage);
};

// protobuf's release GOOGLE_DCHECK: dead code whose temporaries still shape the frame.
#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct String_1413C6C80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
};

struct Item_1413C6C80
{
    int sub_00000001413C6400();   // 0x00000001413C6400
};

template <typename T>
struct RepeatedPtrField
{
    T** ppElements;      // 0x00
    int nSize;           // 0x08

    int size() const
    {
        return nSize;
    }

    T& Get(int nIndex) const
    {
        GOOGLE_DCHECK((nIndex) >= (0));
        GOOGLE_DCHECK((nIndex) < (size()));
        return *ppElements[nIndex];
    }
};

struct Message_1413C6C80
{
    void* pVtbl;
    String_1413C6C80 tUnknownFields;                  // 0x08
    char aUnk18[0x34 - 0x18];
    int nCachedSize;                           // 0x34
    RepeatedPtrField<Item_1413C6C80> tItems;          // 0x38

    int ByteSize();
};

inline int VarintSize32_1413C6C80(unsigned int nValue)
{
    if (nValue < (1 << 7))
        return 1;
    if (nValue < (1 << 14))
        return 2;
    if (nValue < (1 << 21))
        return 3;
    if (nValue < (1 << 28))
        return 4;
    return 5;
}

// Lite message size for one repeated message field (tag byte, length varint and each item) plus the unknown-field
// bytes; caches the total.
// 0x00000001413C6C80
int Message_1413C6C80::ByteSize()
{
    int nTotal = 0;
    nTotal += 1 * tItems.size();
    for (int i = 0; i < tItems.size(); i++)
    {
        const unsigned int nSize = static_cast<unsigned int>(tItems.Get(i).sub_00000001413C6400());
        nTotal += VarintSize32_1413C6C80(nSize) + nSize;
    }
    nTotal += static_cast<int>(tUnknownFields.nSize);
    nCachedSize = nTotal;
    return nTotal;
}
