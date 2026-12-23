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
struct Bounds
{
    int aValues[8];
};
struct Source
{
    void* pHandle;                          // 0x00
    char unk0x08[0x78];
    Bounds tBounds;                         // 0x80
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
struct Owner_140D593E0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual bool IsPlaying(EntryRef* pRef);   // 0x1B0
};
int sub_0000000140D7FF60(void* hHandle, int* p0, int* p1, int* p2, int* p3, int* p4, int* p5, int* p6, int* p7);   // 0x0000000140D7FF60
// iblis: differs the same object under the type this unit uses

// Reads the eight values kept for a sound; those of a playing one are fetched from its channel first.
// 0x0000000140D5D090
bool sub_0000000140D5D090(Owner_140D593E0* pOwner, EntryRef* pRef, Bounds* pOut)
{
    if (!pRef->pEntry || pRef->IsEmpty())
        return false;
    Source* pSource = pRef->pEntry->pSource;
    if (!pSource)
        return false;
    if (pOwner->IsPlaying(pRef))
    {
        Bounds tBounds;
        if (sub_0000000140D7FF60(pSource->pHandle, &tBounds.aValues[0], &tBounds.aValues[1], &tBounds.aValues[2], &tBounds.aValues[3], &tBounds.aValues[4], &tBounds.aValues[5], &tBounds.aValues[6], &tBounds.aValues[7]) != 0)
            return false;
        pSource->tBounds = tBounds;
    }
    *pOut = pSource->tBounds;
    return true;
}
