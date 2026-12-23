#include <atomic>
// The shared pointer's control block.
struct RefCount
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    std::atomic<long> nUses;                // 0x08
    std::atomic<long> nWeaks;               // 0x0C
};
struct Source
{
    char unk0x00[0x80];
    float aLevels[8];                       // 0x80
    char unk0xA0[4];
    unsigned int nSet;                      // 0xA4
    unsigned int nChanged;                  // 0xA8
};
struct Entry
{
    char unk0x00[8];
    RefCount* pRep;                         // 0x08
    Source* pSource;                        // 0x10
};
// A reference to an entry.
struct EntryRef
{
    Entry* pEntry;

    bool IsEmpty() const { return pEntry->pRep ? pEntry->pRep->nUses.load() == 0 : true; }
};
struct Owner_140D593E0;
struct EntryRef_140D593E0;
bool sub_0000000140D593E0(Owner_140D593E0* pOwner, EntryRef_140D593E0* pRef, int nMode);   // 0x0000000140D593E0

struct Levels
{
    float aValues[8];
};
inline const float& Clamp(const float& f, const float& fLow, const float& fHigh)
{
    return fLow > f ? fLow : (f > fHigh ? fHigh : f);
}

// Takes eight levels for a sound, each kept between 0 and 5, marks them as set and has them applied.
// 0x0000000140D5CF90
bool sub_0000000140D5CF90(Owner_140D593E0* pOwner, EntryRef* pRef, const Levels* pLevels, bool bPanned)
{
    EntryRef* const pSound = pRef;
    if (!pSound->pEntry || pSound->IsEmpty())
        return false;
    // Not original: the entry is kept in the parameter's own variable, which settles the registers.
    Source*& pSource = reinterpret_cast<Source*&>(pRef);
    pSource = pSound->pEntry->pSource;
    if (!pSource)
        return false;
    reinterpret_cast<Levels&>(pSource->aLevels) = *pLevels;
    for (float& fLevel : pSource->aLevels)
    {
        if (fLevel < 0.0f || fLevel > 5.0f)
            fLevel = Clamp(fLevel, 0.0f, 5.0f);
    }
    if (bPanned)
    {
        pSource->nSet |= 0x800;
        pSource->nChanged |= 0x800;
    }
    else
    {
        pSource->nSet |= 0x400;
        pSource->nChanged |= 0x400;
    }
    return sub_0000000140D593E0(pOwner, reinterpret_cast<EntryRef_140D593E0*>(pSound), 0);
}
