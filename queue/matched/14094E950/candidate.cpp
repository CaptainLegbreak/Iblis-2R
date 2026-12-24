extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct D2Buffer140951F70Strc
{
    char* pData;                        // 0x00
    long long nSize;                    // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[8];                    // 0x18

    D2Buffer140951F70Strc();   // 0x0000000140951F70
};

struct Bucket_14094E950
{
    D2Buffer140951F70Strc tBuffer;      // 0x00
    char aPad20[0x18];
};

struct Table_14094E950
{
    void* aFirst[3];                    // 0x00
    void* aSecond[3];                   // 0x18
    Bucket_14094E950 aBuckets[3];       // 0x30
    void* aThird[3];                    // 0xD8

    Table_14094E950();
};

// Constructor: builds the three buckets, then clears the three per-bucket pointers and each bucket's slots (as many
// as the first bucket holds).
// 0x000000014094E950
Table_14094E950::Table_14094E950()
{
    for (int i = 0; i < 3; ++i)
    {
        aFirst[i] = nullptr;
        aSecond[i] = nullptr;
        aThird[i] = nullptr;
        memset(aBuckets[i].tBuffer.pData, 0, aBuckets[0].tBuffer.nSize * sizeof(void*));
    }
}
