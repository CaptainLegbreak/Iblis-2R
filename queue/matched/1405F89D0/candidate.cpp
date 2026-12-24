class Heap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_1405F8A90
{
    virtual void Destroy(unsigned int nFlags);
};

void sub_00000001405F8A90(Object_1405F8A90** ppFirst, Object_1405F8A90** ppLast);   // 0x00000001405F8A90

struct OwnedVector_1405F89D0
{
    Object_1405F8A90** pData;               // 0x00
    unsigned long long nSize;               // 0x08
};

inline void Delete_1405F89D0(Object_1405F8A90* pObject)
{
    if (pObject)
    {
        pObject->Destroy(0);
        ((Heap*)((char*)&g_0000000141998D18))->free(pObject);
    }
}

// Erases one owned pointer: moves the later ones down a slot (deleting each object they replace), deletes what is
// left past the new end, and returns the position.
// 0x00000001405F89D0
Object_1405F8A90** sub_00000001405F89D0(OwnedVector_1405F89D0* pVector, Object_1405F8A90** ppWhere)
{
    Object_1405F8A90** ppOut = ppWhere;
    Object_1405F8A90** ppEnd = pVector->pData + pVector->nSize;
    for (Object_1405F8A90** ppIn = ppWhere + 1; ppIn != ppEnd; ++ppIn, ++ppOut)
    {
        Object_1405F8A90* pMoved = *ppIn;
        *ppIn = 0;
        Object_1405F8A90* pOld = *ppOut;
        *ppOut = pMoved;
        Delete_1405F89D0(pOld);
    }
    sub_00000001405F8A90(ppOut, pVector->pData + pVector->nSize);
    --pVector->nSize;
    return ppWhere;
}
