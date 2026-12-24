// Event handler (a lambda capturing the event type and the registry): when the event is of the captured type,
// sets or clears bit 0 of the entity's flags, in whichever component it has (the 32-byte one, the 0xB4-byte one
// at 0x9C, or else the object 0x1404EDD10 finds, whose shared flags are updated first).
struct Registry_1405259B0;

template <class T, unsigned long long Stride>
struct Pool_1405259B0
{
    char unk0x00[0x08];
    unsigned int** ppPages;                 // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char unk0x18[0x38 - 0x18];
    T* pValues;                             // 0x38

    __forceinline bool Contains(unsigned int nEntity)
    {
        unsigned long long nPage = (nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage]
            && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
    __forceinline unsigned long long Index(unsigned int nEntity)
    {
        return ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
    __forceinline T* TryGet(unsigned int nEntity)
    {
        return Contains(nEntity) ? &pValues[Index(nEntity)] : nullptr;
    }
};

struct First_1405259B0
{
    unsigned int nFlags;                    // 0x00
    char unk0x04[0x1C];
};

struct Second_1405259B0
{
    char unk0x00[0x9C];
    unsigned int nFlags;                    // 0x9C
    char unk0xA0[0x14];
};

typedef Pool_1405259B0<First_1405259B0, 0x20> FirstPool_1405259B0;
typedef Pool_1405259B0<Second_1405259B0, 0xB4> SecondPool_1405259B0;
struct Registry_140538060
{
    FirstPool_1405259B0& Assure();   // 0x0000000140538060
};
struct Registry_140537E50
{
    SecondPool_1405259B0& Assure();   // 0x0000000140537E50
};

struct Shared_1405259B0
{
    unsigned int* pFlags;                   // 0x00
    unsigned int nFlags;                    // 0x08
};
enum class Entity : unsigned int {};
struct Component_1404EDD10
{
    char aData[0x88];
};
struct Registry_1404CC7E0;
Component_1404EDD10* sub_00000001404EDD10(Registry_1404CC7E0* pRegistry, Entity nEntity);   // 0x00000001404EDD10
struct Filter_1408A8A20;
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20

struct Event_1405259B0
{
    int nType;                              // 0x00
    bool bSet;                              // 0x04
};

struct Handler_1405259B0
{
    const int* pType;                       // 0x00
    Registry_1405259B0** ppRegistry;        // 0x08

    void operator()(unsigned int nEntity, const Event_1405259B0& tEvent) const;
    __forceinline Registry_1405259B0* Registry() const { return *ppRegistry; }
};

__forceinline void SetShared_1405259B0(unsigned int* pSharedFlags, bool bSet)
{
    unsigned int nOld = *pSharedFlags;
    if (bSet)
    {
        unsigned int nNew = nOld | 1;
        if (nOld != nNew)
        {
            *pSharedFlags = nNew;
            sub_00000001408A8A20((Filter_1408A8A20*)pSharedFlags);
        }
    }
    else
    {
        unsigned int nNew = nOld & ~1u;
        if (nOld != nNew)
        {
            *pSharedFlags = nNew;
            sub_00000001408A8A20((Filter_1408A8A20*)pSharedFlags);
        }
    }
}

// 0x00000001405259B0
void Handler_1405259B0::operator()(unsigned int nEntity, const Event_1405259B0& tEvent) const
{
    if (tEvent.nType != *pType)
        return;
    unsigned int* pFlags;
    First_1405259B0* pFirst = ((Registry_140538060*)Registry())->Assure().TryGet(nEntity);
    if (pFirst)
    {
        pFlags = &pFirst->nFlags;
    }
    else
    {
        Second_1405259B0* pSecond = ((Registry_140537E50*)Registry())->Assure().TryGet(nEntity);
        if (pSecond)
        {
            pFlags = &pSecond->nFlags;
        }
        else
        {
            Shared_1405259B0* pShared = (Shared_1405259B0*)sub_00000001404EDD10((Registry_1404CC7E0*)Registry(), (Entity)nEntity);
            if (!pShared)
                return;
            SetShared_1405259B0(pShared->pFlags, tEvent.bSet);
            pFlags = &pShared->nFlags;
        }
    }
    if (pFlags)
    {
        if (tEvent.bSet)
            *pFlags |= 1;
        else
            *pFlags &= ~1u;
    }
}
