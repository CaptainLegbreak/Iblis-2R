struct Node_1404A44E0;
struct Iterator_1404A44E0
{
    Node_1404A44E0* pNode;                  // 0x00
    Node_1404A44E0** ppBucket;              // 0x08
    Node_1404A44E0** ppEnd;                 // 0x10

    Iterator_1404A44E0(Node_1404A44E0* p, Node_1404A44E0** ppB, Node_1404A44E0** ppE);
};
struct Map_1404A44E0
{
    unsigned long long nBuckets;            // 0x00
    Node_1404A44E0** pBuckets;              // 0x08

    Iterator_1404A44E0 sub_00000001404A44E0(const unsigned long long& rKey);   // 0x00000001404A44E0
};

struct Registry_1412B1290
{
    unsigned char pad000[0xB0];
    Map_1404A44E0 tMap;                     // 0xB0
};

struct Object_1412B1290
{
    Registry_1412B1290* pRegistry;          // 0x000
    unsigned char pad008[0x1E8 - 0x8];
    unsigned long long nKey;                // 0x1E8
};

bool sub_00000001412B1AB0(void* pTarget, unsigned long long nBytes, Object_1412B1290* pObject);   // 0x00000001412B1AB0

// Whether the object is in its registry's map already.
inline bool Knows(Object_1412B1290* p)
{
    return p->pRegistry->tMap.sub_00000001404A44E0(p->nKey).pNode != nullptr;
}
inline unsigned long long Take(void* pTarget, unsigned long long nBytes, Object_1412B1290* p)
{
    return sub_00000001412B1AB0(pTarget, nBytes, p) ? nBytes : 0;
}
inline unsigned long long TryTake(void* pTarget, unsigned long long nCount, unsigned long long nSize, Object_1412B1290* p)
{
    if (!p)
        return 0;
    if (Knows(p))
        return 0;
    return Take(pTarget, nCount * nSize, p);
}

// The object, handed over as one pointer by value.
struct ObjectRef_1412B1290
{
    Object_1412B1290* p;                    // 0x00
};

// Returns nCount * nSize when the object is not yet in its registry's map and 0x1412B1AB0 accepts that many bytes,
// otherwise 0.
// 0x00000001412B1290
unsigned long long sub_00000001412B1290(void* pTarget, unsigned long long nCount, unsigned long long nSize, ObjectRef_1412B1290 tObject)
{
    return TryTake(pTarget, nCount, nSize, tObject.p);
}
