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

Object_1406683D0** sub_0000000140668310(OwnedVector_140668310* pVector, Object_1406683D0** ppWhere);   // 0x0000000140668310

struct Owner_14068FB80
{
    unsigned char pad00[0x58];
    OwnedVector_140668310 tOwned;           // 0x58
    unsigned char pad68[0x38];
    Object_1406683D0** pPending;            // 0xA0
    unsigned long long nPending;            // 0xA8
};

// Deletes every pending object: takes it out of the owned list (if present there) and destroys it; then empties
// the pending list.
// 0x000000014068FB80
void sub_000000014068FB80(Owner_14068FB80* pThis)
{
    Object_1406683D0** ppEnd = pThis->pPending + pThis->nPending;
    for (Object_1406683D0** pp = pThis->pPending; pp != ppEnd; ++pp)
    {
        Object_1406683D0* pTarget = *pp;
        Object_1406683D0** ppFirst = pThis->tOwned.pData;
        Object_1406683D0** ppLast = ppFirst + pThis->tOwned.nSize;
        for (Object_1406683D0** it = ppFirst; it != ppLast; ++it)
        {
            Object_1406683D0* pObject = *it;
            if (pObject == pTarget)
            {
                *it = nullptr;
                sub_0000000140668310(&pThis->tOwned, it);
                Delete_140668310(pObject);
                break;
            }
        }
    }
    pThis->nPending = 0;
}
