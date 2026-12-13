struct HashIter_141337D40
{
    void* pNode;                            // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};

struct HashMap_141337D40
{
    unsigned char aOpaque[1];
};

HashIter_141337D40* sub_00000001404F14E0(HashMap_141337D40* pMap, HashIter_141337D40* pResult, const void* pKey);   // 0x00000001404F14E0

struct Registry_141337D40
{
    unsigned char pad000[0xB0];
    HashMap_141337D40 tMap;                 // 0xB0
};

struct Object_141337D40
{
    Registry_141337D40* pRegistry;          // 0x000
    unsigned char pad008[0x1E8 - 0x8];
    unsigned long long nKey;                // 0x1E8
};

bool sub_0000000141338560(void* pTarget, unsigned long long nBytes, Object_141337D40* pObject);   // 0x0000000141338560

// Returns nCount * nSize when the object is not yet in its registry's map and 0x141338560 accepts that many bytes,
// otherwise 0.
// 0x0000000141337D40
unsigned long long sub_0000000141337D40(void* pTarget, unsigned long long nCount, unsigned long long nSize, Object_141337D40* pObject)
{
    if (pObject)
    {
        HashIter_141337D40 tIter;
        if (!sub_00000001404F14E0(&pObject->pRegistry->tMap, &tIter, &pObject->nKey)->pNode)
        {
            unsigned long long nBytes = nCount * nSize;
            if (sub_0000000141338560(pTarget, nBytes, pObject))
                return nBytes;
        }
    }
    return 0;
}
