// Event handler (a lambda capturing the event type and the registry): when the event is of the captured type,
// sets or clears bit 0 of the entity's flags, in whichever component it has (the 32-byte one, the 0xB4-byte one
// at 0x9C, or else the object 0x14055C660 finds, whose shared flags are updated first).
struct Registry_1405942E0;

template <class T, unsigned long long Stride>
struct Pool_1405942E0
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

struct First_1405942E0
{
    unsigned int nFlags;                    // 0x00
    char unk0x04[0x1C];
};

struct Second_1405942E0
{
    char unk0x00[0x9C];
    unsigned int nFlags;                    // 0x9C
    char unk0xA0[0x14];
};

typedef Pool_1405942E0<First_1405942E0, 0x20> FirstPool_1405942E0;
typedef Pool_1405942E0<Second_1405942E0, 0xB4> SecondPool_1405942E0;
struct Registry_1405A6990
{
    FirstPool_1405942E0& Assure();   // 0x00000001405A6990
};
struct Registry_1405A6780
{
    SecondPool_1405942E0& Assure();   // 0x00000001405A6780
};

struct Shared_1405942E0
{
    unsigned int* pFlags;                   // 0x00
    unsigned int nFlags;                    // 0x08
};
enum class Entity : unsigned int {};
struct Component_14055C660
{
    char aData[0x88];
};
struct Registry_14053B080;
Component_14055C660* sub_000000014055C660(Registry_14053B080* pRegistry, Entity nEntity);   // 0x000000014055C660
struct Filter_14091A030;
void sub_000000014091A030(Filter_14091A030* pFilter);   // 0x000000014091A030

struct Event_1405942E0
{
    int nType;                              // 0x00
    bool bSet;                              // 0x04
};

struct Handler_1405942E0
{
    const int* pType;                       // 0x00
    Registry_1405942E0** ppRegistry;        // 0x08

    void operator()(unsigned int nEntity, const Event_1405942E0& tEvent) const;
    __forceinline Registry_1405942E0* Registry() const { return *ppRegistry; }
};

__forceinline void SetShared_1405942E0(unsigned int* pSharedFlags, bool bSet)
{
    unsigned int nOld = *pSharedFlags;
    if (bSet)
    {
        unsigned int nNew = nOld | 1;
        if (nOld != nNew)
        {
            *pSharedFlags = nNew;
            sub_000000014091A030((Filter_14091A030*)pSharedFlags);
        }
    }
    else
    {
        unsigned int nNew = nOld & ~1u;
        if (nOld != nNew)
        {
            *pSharedFlags = nNew;
            sub_000000014091A030((Filter_14091A030*)pSharedFlags);
        }
    }
}

// 0x00000001405942E0
void Handler_1405942E0::operator()(unsigned int nEntity, const Event_1405942E0& tEvent) const
{
    if (tEvent.nType != *pType)
        return;
    unsigned int* pFlags;
    First_1405942E0* pFirst = ((Registry_1405A6990*)Registry())->Assure().TryGet(nEntity);
    if (pFirst)
    {
        pFlags = &pFirst->nFlags;
    }
    else
    {
        Second_1405942E0* pSecond = ((Registry_1405A6780*)Registry())->Assure().TryGet(nEntity);
        if (pSecond)
        {
            pFlags = &pSecond->nFlags;
        }
        else
        {
            Shared_1405942E0* pShared = (Shared_1405942E0*)sub_000000014055C660((Registry_14053B080*)Registry(), (Entity)nEntity);
            if (!pShared)
                return;
            SetShared_1405942E0(pShared->pFlags, tEvent.bSet);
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
