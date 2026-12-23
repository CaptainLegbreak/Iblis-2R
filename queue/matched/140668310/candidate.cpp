class Heap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Object_1406683D0
{
    virtual void Destroy(unsigned int nFlags);
};

void sub_00000001406683D0(Object_1406683D0** ppFirst, Object_1406683D0** ppLast);   // 0x00000001406683D0

struct OwnedVector_140668310
{
    Object_1406683D0** pData;               // 0x00
    unsigned long long nSize;               // 0x08
};

inline void Delete_140668310(Object_1406683D0* pObject)
{
    if (pObject)
    {
        pObject->Destroy(0);
        ((Heap*)((char*)&g_0000000141A87F18))->free(pObject);
    }
}

// Erases one owned pointer: moves the later ones down a slot (deleting each object they replace), deletes what is
// left past the new end, and returns the position.
// 0x0000000140668310
Object_1406683D0** sub_0000000140668310(OwnedVector_140668310* pVector, Object_1406683D0** ppWhere)
{
    Object_1406683D0** ppOut = ppWhere;
    Object_1406683D0** ppEnd = pVector->pData + pVector->nSize;
    for (Object_1406683D0** ppIn = ppWhere + 1; ppIn != ppEnd; ++ppIn, ++ppOut)
    {
        Object_1406683D0* pMoved = *ppIn;
        *ppIn = 0;
        Object_1406683D0* pOld = *ppOut;
        *ppOut = pMoved;
        Delete_140668310(pOld);
    }
    sub_00000001406683D0(ppOut, pVector->pData + pVector->nSize);
    --pVector->nSize;
    return ppWhere;
}
