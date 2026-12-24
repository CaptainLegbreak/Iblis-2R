extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct Object_140562220
{
    char ab0000[0x10];
    unsigned int* pChildren;                // 0x10
    unsigned long long nChildren;           // 0x18
    char ab0020[0xA8 - 0x20];
    unsigned int nEntity;                   // 0xA8
};

struct SharedPtr_140562220
{
    Object_140562220* pObject;              // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    __forceinline ~SharedPtr_140562220()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            const long nLeft = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nLeft - 1 == 0)
                pCount->DeleteThis();
        }
    }
};
struct Index_140536880
{
    char unk0x00[0x08];
    unsigned int** pPagesBegin;             // 0x08
    unsigned int** pPagesEnd;               // 0x10
};
struct Pool_140536880
{
    char unk0x00[0x20];
    Index_140536880* pIndex;                // 0x20
};
struct Registry_140536880
{
    Pool_140536880* pPoolsBegin;            // 0x00
    Pool_140536880* pPoolsEnd;              // 0x08
    char unk0x10[0x30 - 0x10];
    unsigned int* pEntitiesBegin;           // 0x30
    unsigned int* pEntitiesEnd;             // 0x38

    __forceinline bool Valid(unsigned int nEntity) const
    {
        const unsigned long long nIndex = nEntity & 0xFFFFF;
        return nIndex < (unsigned long long)(pEntitiesEnd - pEntitiesBegin) && pEntitiesBegin[nIndex] == nEntity;
    }
};
bool sub_0000000140536880(Registry_140536880* pRegistry, unsigned int nHandle);   // 0x0000000140536880
int sub_000000014059B7D0();   // 0x000000014059B7D0

__forceinline bool Has_14059B7D0(Registry_140536880* pRegistry, unsigned int nHandle)
{
    unsigned long long nType = (unsigned int)sub_000000014059B7D0();
    if (nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        Index_140536880* pIndex = pRegistry->pPoolsBegin[nType].pIndex;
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

struct World_1406DB100 { char pad[0x68]; Registry_140536880* pRegistry; };
void* sub_00000001406DB100();   // 0x00000001406DB100

// Whether the object, or one of its children, carries the component.
// 0x000000014055CB90
bool sub_000000014055CB90(void* pUnused, SharedPtr_140562220 pObject)
{
    World_1406DB100* pWorld = (World_1406DB100*)sub_00000001406DB100();
    Registry_140536880* pRegistry = pWorld->pRegistry;
    const unsigned int nEntity = pObject.pObject->nEntity;
    if (!pRegistry->Valid(nEntity))
        return false;
    if (Has_14059B7D0(pRegistry, nEntity))
        return true;
    for (unsigned int *p = pObject.pObject->pChildren, *pEnd = p + pObject.pObject->nChildren; p != pEnd; ++p)
    {
        if (sub_0000000140536880(pWorld->pRegistry, *p))
            return true;
    }
    return false;
}
