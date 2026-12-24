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

Object_1405F8A90** sub_00000001405F89D0(OwnedVector_1405F89D0* pVector, Object_1405F8A90** ppWhere);   // 0x00000001405F89D0

struct Owner_140620060
{
    unsigned char pad00[0x58];
    OwnedVector_1405F89D0 tOwned;           // 0x58
    unsigned char pad68[0x38];
    Object_1405F8A90** pPending;            // 0xA0
    unsigned long long nPending;            // 0xA8
};

// Deletes every pending object: takes it out of the owned list (if present there) and destroys it; then empties
// the pending list.
// 0x0000000140620060
void sub_0000000140620060(Owner_140620060* pThis)
{
    Object_1405F8A90** ppEnd = pThis->pPending + pThis->nPending;
    for (Object_1405F8A90** pp = pThis->pPending; pp != ppEnd; ++pp)
    {
        Object_1405F8A90* pTarget = *pp;
        Object_1405F8A90** ppFirst = pThis->tOwned.pData;
        Object_1405F8A90** ppLast = ppFirst + pThis->tOwned.nSize;
        for (Object_1405F8A90** it = ppFirst; it != ppLast; ++it)
        {
            Object_1405F8A90* pObject = *it;
            if (pObject == pTarget)
            {
                *it = nullptr;
                sub_00000001405F89D0(&pThis->tOwned, it);
                Delete_1405F89D0(pObject);
                break;
            }
        }
    }
    pThis->nPending = 0;
}
