struct SmallArray4_14085FB50
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[4 * 0x30];             // 0x18
};

struct SmallArray2_14085FB50
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[2 * 0x10];             // 0x18
};

struct HashMap_14085FB50
{
    unsigned long long nBuckets;        // 0x00
    void* pFirst;                       // 0x08
    void* pBuckets;                     // 0x10
    float fMaxLoad;                     // 0x18
};

struct Vector_14085FB50
{
    void* pData;                        // 0x00
    void* pEnd;                         // 0x08
    void* pCapacity;                    // 0x10
};

struct Object_14085FB50
{
    void* p00;                          // 0x00
    char aPad08[0x10];
    Vector_14085FB50 tVector;           // 0x18
    SmallArray4_14085FB50 tArray;       // 0x30
    SmallArray2_14085FB50 tArray0;      // 0x108
    SmallArray2_14085FB50 tArray1;      // 0x140
    SmallArray2_14085FB50 tArray2;      // 0x178
    SmallArray2_14085FB50 tArray3;      // 0x1B0
    HashMap_14085FB50 tMap0;            // 0x1E8
    HashMap_14085FB50 tMap1;            // 0x208
    HashMap_14085FB50 tMap2;            // 0x228
    HashMap_14085FB50 tMap3;            // 0x248

    Object_14085FB50();
};

static __forceinline void InitArray_14085FB50(SmallArray2_14085FB50& tArray)
{
    tArray.pData = tArray.aInline;
    tArray.nSize = 0;
    tArray.nCapacity = 0x8000000000000002ull;
}

static __forceinline void InitMap_14085FB50(HashMap_14085FB50& tMap)
{
    tMap.nBuckets = 8;
    tMap.pBuckets = nullptr;
    tMap.pFirst = nullptr;
    tMap.fMaxLoad = 1.0f;
}

// 0x000000014085FB50
Object_14085FB50::Object_14085FB50()
{
    tMap0.nBuckets = 8;
    p00 = nullptr;
    tVector.pData = nullptr;
    tVector.pEnd = nullptr;
    tVector.pCapacity = nullptr;
    tArray.pData = tArray.aInline;
    tArray.nSize = 0;
    tArray.nCapacity = 0x8000000000000004ull;
    InitArray_14085FB50(tArray0);
    InitArray_14085FB50(tArray1);
    InitArray_14085FB50(tArray2);
    InitArray_14085FB50(tArray3);
    tMap0.pBuckets = nullptr;
    tMap0.pFirst = nullptr;
    tMap0.fMaxLoad = 1.0f;
    InitMap_14085FB50(tMap1);
    InitMap_14085FB50(tMap2);
    InitMap_14085FB50(tMap3);
}
