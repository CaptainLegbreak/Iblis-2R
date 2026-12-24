struct HashIter_1412B1290
{
    void* pNode;                            // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};

struct HashMap_1412B1290
{
    unsigned char aOpaque[1];
};

HashIter_1412B1290* sub_00000001404A44E0(HashMap_1412B1290* pMap, HashIter_1412B1290* pResult, const void* pKey);   // 0x00000001404A44E0

struct Registry_1412B1290
{
    unsigned char pad000[0xB0];
    HashMap_1412B1290 tMap;                 // 0xB0
};

struct Object_1412B1290
{
    Registry_1412B1290* pRegistry;          // 0x000
    unsigned char pad008[0x1E8 - 0x8];
    unsigned long long nKey;                // 0x1E8
};

bool sub_00000001412B1AB0(void* pTarget, unsigned long long nBytes, Object_1412B1290* pObject);   // 0x00000001412B1AB0

// Returns nCount * nSize when the object is not yet in its registry's map and 0x1412B1AB0 accepts that many bytes,
// otherwise 0.
// 0x00000001412B1290
unsigned long long sub_00000001412B1290(void* pTarget, unsigned long long nCount, unsigned long long nSize, Object_1412B1290* pObject)
{
    if (pObject)
    {
        HashIter_1412B1290 tIter;
        if (!sub_00000001404A44E0(&pObject->pRegistry->tMap, &tIter, &pObject->nKey)->pNode)
        {
            unsigned long long nBytes = nCount * nSize;
            if (sub_00000001412B1AB0(pTarget, nBytes, pObject))
                return nBytes;
        }
    }
    return 0;
}
