extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct Object_1404F37C0
{
    char ab0000[0x10];
    unsigned int* pChildren;                // 0x10
    unsigned long long nChildren;           // 0x18
    char ab0020[0xA8 - 0x20];
    unsigned int nEntity;                   // 0xA8
};

struct SharedPtr_1404F37C0
{
    Object_1404F37C0* pObject;              // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    __forceinline ~SharedPtr_1404F37C0()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};
struct Index_1404C7FE0
{
    char unk0x00[0x08];
    unsigned int** pPagesBegin;             // 0x08
    unsigned int** pPagesEnd;               // 0x10
};
struct Pool_1404C7FE0
{
    char unk0x00[0x20];
    Index_1404C7FE0* pIndex;                // 0x20
};
struct Registry_1404C7FE0
{
    Pool_1404C7FE0* pPoolsBegin;            // 0x00
    Pool_1404C7FE0* pPoolsEnd;              // 0x08
    char unk0x10[0x30 - 0x10];
    unsigned int* pEntitiesBegin;           // 0x30
    unsigned int* pEntitiesEnd;             // 0x38

    __forceinline bool Valid(unsigned int nEntity) const
    {
        const unsigned long long nIndex = nEntity & 0xFFFFF;
        return nIndex < (unsigned long long)(pEntitiesEnd - pEntitiesBegin) && pEntitiesBegin[nIndex] == nEntity;
    }
};
bool sub_00000001404C7FE0(Registry_1404C7FE0* pRegistry, unsigned int nHandle);   // 0x00000001404C7FE0
int sub_000000014052CEA0();   // 0x000000014052CEA0

__forceinline bool Has_14052CEA0(Registry_1404C7FE0* pRegistry, unsigned int nHandle)
{
    unsigned long long nType = (unsigned int)sub_000000014052CEA0();
    if (nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        Index_1404C7FE0* pIndex = pRegistry->pPoolsBegin[nType].pIndex;
        if (pIndex)
        {
            const unsigned long long nPage = (nHandle >> 8) & 0xFFF;
            if (nPage < (unsigned long long)(pIndex->pPagesEnd - pIndex->pPagesBegin))
            {
                const unsigned int* pSlots = pIndex->pPagesBegin[nPage];
                if (pSlots && (pSlots[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
                    return true;
            }
        }
    }
    return false;
}

struct World_14066B4D0 { char pad[0x68]; Registry_1404C7FE0* pRegistry; };
void* sub_000000014066B4D0();   // 0x000000014066B4D0

// Whether the object, or one of its children, carries the component.
// 0x00000001404EE240
bool sub_00000001404EE240(void* pUnused, SharedPtr_1404F37C0 pObject)
{
    World_14066B4D0* pWorld = (World_14066B4D0*)sub_000000014066B4D0();
    Registry_1404C7FE0* pRegistry = pWorld->pRegistry;
    const unsigned int nEntity = pObject.pObject->nEntity;
    if (!pRegistry->Valid(nEntity))
        return false;
    if (Has_14052CEA0(pRegistry, nEntity))
        return true;
    for (unsigned int *p = pObject.pObject->pChildren, *pEnd = p + pObject.pObject->nChildren; p != pEnd; ++p)
    {
        if (sub_00000001404C7FE0(pWorld->pRegistry, *p))
            return true;
    }
    return false;
}
