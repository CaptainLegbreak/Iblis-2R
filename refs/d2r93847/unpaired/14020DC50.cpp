// 0x000000014020DC50  Source/D2Client/UI/LootFilterParser.cpp
// D2R-only (loot filter): a loot filter profile's constructor: enabled, an empty name (blz::string, inline buffer
// of 15, cleared through 0x140076210), six empty blz hash sets (8 buckets, load factor 1.0) with two flags between,
// and a version of 1.

struct LootFilterString;

void sub_0000000140076210_Reserve(LootFilterString* pString, unsigned long long nCapacity);   // 0x0000000140076210

struct LootFilterString
{
    char* pData;                                       // +0x00
    unsigned long long nLength;                        // +0x08
    unsigned long long nCapacity;                      // +0x10
    char aBuffer[16];                                  // +0x18

    LootFilterString()
    {
        pData = aBuffer;
        nLength = 0;
        nCapacity = 0x800000000000000F;
        pData[0] = '\0';
        sub_0000000140076210_Reserve(this, 0);
        pData[0] = '\0';
        nLength = 0;
    }
};

struct LootFilterHashSet
{
    unsigned long long m_bucketCount;                  // +0x00
    void** m_buckets;                                  // +0x08
    unsigned long long m_size;                         // +0x10
    float m_maxLoadFactor;                             // +0x18

    LootFilterHashSet()
    {
        m_size = 0;
        m_buckets = nullptr;
        m_bucketCount = 8;
        m_maxLoadFactor = 1.0f;
    }
};

struct LootFilterProfile
{
    bool bEnabled;                                     // +0x000
    LootFilterString tName;                            // +0x008
    int nUnk30;                                        // +0x030
    LootFilterHashSet tSet38;                          // +0x038
    LootFilterHashSet tSet58;                          // +0x058
    LootFilterHashSet tSet78;                          // +0x078
    LootFilterHashSet tSet98;                          // +0x098
    bool bUnkB8;                                       // +0x0B8
    LootFilterHashSet tSetC0;                          // +0x0C0
    LootFilterHashSet tSetE0;                          // +0x0E0
    bool bUnk100;                                      // +0x100
    int nVersion;                                      // +0x104

    LootFilterProfile();
};

// 0x000000014020DC50
LootFilterProfile::LootFilterProfile() : bEnabled(true), nUnk30(0), bUnkB8(false), bUnk100(false), nVersion(1)
{
}
