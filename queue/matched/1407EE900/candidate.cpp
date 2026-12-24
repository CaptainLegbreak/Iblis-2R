struct SmallArray4_1407EE900
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[4 * 0x30];             // 0x18
};

struct SmallArray2_1407EE900
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[2 * 0x10];             // 0x18
};

struct HashMap_1407EE900
{
    unsigned long long nBuckets;        // 0x00
    void* pFirst;                       // 0x08
    void* pBuckets;                     // 0x10
    float fMaxLoad;                     // 0x18
};

struct Vector_1407EE900
{
    void* pData;                        // 0x00
    void* pEnd;                         // 0x08
    void* pCapacity;                    // 0x10
};

struct Object_1407EE900
{
    void* p00;                          // 0x00
    char aPad08[0x10];
    Vector_1407EE900 tVector;           // 0x18
    SmallArray4_1407EE900 tArray;       // 0x30
    SmallArray2_1407EE900 tArray0;      // 0x108
    SmallArray2_1407EE900 tArray1;      // 0x140
    SmallArray2_1407EE900 tArray2;      // 0x178
    SmallArray2_1407EE900 tArray3;      // 0x1B0
    HashMap_1407EE900 tMap0;            // 0x1E8
    HashMap_1407EE900 tMap1;            // 0x208
    HashMap_1407EE900 tMap2;            // 0x228
    HashMap_1407EE900 tMap3;            // 0x248

    Object_1407EE900();
};

static __forceinline void InitArray_1407EE900(SmallArray2_1407EE900& tArray)
{
    tArray.pData = tArray.aInline;
    tArray.nSize = 0;
    tArray.nCapacity = 0x8000000000000002ull;
}

static __forceinline void InitMap_1407EE900(HashMap_1407EE900& tMap)
{
    tMap.nBuckets = 8;
    tMap.pBuckets = nullptr;
    tMap.pFirst = nullptr;
    tMap.fMaxLoad = 1.0f;
}

// 0x00000001407EE900
Object_1407EE900::Object_1407EE900()
{
    tMap0.nBuckets = 8;
    p00 = nullptr;
    tVector.pData = nullptr;
    tVector.pEnd = nullptr;
    tVector.pCapacity = nullptr;
    tArray.pData = tArray.aInline;
    tArray.nSize = 0;
    tArray.nCapacity = 0x8000000000000004ull;
    InitArray_1407EE900(tArray0);
    InitArray_1407EE900(tArray1);
    InitArray_1407EE900(tArray2);
    InitArray_1407EE900(tArray3);
    tMap0.pBuckets = nullptr;
    tMap0.pFirst = nullptr;
    tMap0.fMaxLoad = 1.0f;
    InitMap_1407EE900(tMap1);
    InitMap_1407EE900(tMap2);
    InitMap_1407EE900(tMap3);
}
