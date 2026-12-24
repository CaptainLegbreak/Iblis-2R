struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000F;
        pData[0] = 0;
    }
};

// An empty hash map: eight buckets to start, load factor 1.
struct Map_141314320
{
    unsigned long long nBucketCount;    // 0x00
    void* pFirst;                       // 0x08
    void* pLast;                        // 0x10
    float fMaxLoadFactor;               // 0x18

    Map_141314320()
    {
        nBucketCount = 8;
        pLast = nullptr;
        pFirst = nullptr;
        fMaxLoadFactor = 1.0f;
    }
};

struct Vector_141314320
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10

    Vector_141314320() : pData(nullptr), nSize(0), nCapacity(0) {}
};

struct Object_141314320
{
    String_1400357E0 sName0;            // 0x000
    String_1400357E0 sName28;           // 0x028
    String_1400357E0 sName50;           // 0x050
    int n78;                            // 0x078
    String_1400357E0 sName80;           // 0x080
    int nA8;                            // 0x0A8
    short nAC;                          // 0x0AC
    Map_141314320 tMapB0;               // 0x0B0
    Map_141314320 tMapD0;               // 0x0D0
    Vector_141314320 tListF0;           // 0x0F0

    Object_141314320();
};

// Constructor: four empty strings, two empty maps and an empty list.
// 0x0000000141314320
Object_141314320::Object_141314320()
    : n78(0), nA8(0), nAC(0)
{
}
