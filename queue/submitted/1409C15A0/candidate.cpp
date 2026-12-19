extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct D2Buffer1409C4BC0Strc
{
    char* pData;                        // 0x00
    long long nSize;                    // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[8];                    // 0x18

    D2Buffer1409C4BC0Strc();   // 0x00000001409C4BC0
};

struct Bucket_1409C15A0
{
    D2Buffer1409C4BC0Strc tBuffer;      // 0x00
    char aPad20[0x18];
};

struct Table_1409C15A0
{
    void* aFirst[3];                    // 0x00
    void* aSecond[3];                   // 0x18
    Bucket_1409C15A0 aBuckets[3];       // 0x30
    void* aThird[3];                    // 0xD8

    Table_1409C15A0();
};

// Constructor: builds the three buckets, then clears the three per-bucket pointers and each bucket's slots (as many
// as the first bucket holds).
// 0x00000001409C15A0
Table_1409C15A0::Table_1409C15A0()
{
    for (int i = 0; i < 3; ++i)
    {
        aFirst[i] = nullptr;
        aSecond[i] = nullptr;
        aThird[i] = nullptr;
        memset(aBuckets[i].tBuffer.pData, 0, aBuckets[0].tBuffer.nSize * sizeof(void*));
    }
}
