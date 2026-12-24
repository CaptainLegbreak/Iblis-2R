// iblis: std:c++17
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct Handle_14090BB60
{
    void* pObject;                      // 0x00
    void* pExtra;                       // 0x08
};

bool sub_000000014090BC90(Handle_14090BB60* pHandle, long long nId, void* pArg);   // 0x000000014090BC90

struct Desc_14090BBC0
{
    int nType;                              // 0x00
    void* pArg;                             // 0x08
    long long nId;                          // 0x10
};

// The shared owner's reference counts, as the standard library's shared pointer keeps them.
struct RefCount_14090BBC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct DescPtr_14090BBC0
{
    Desc_14090BBC0* pDesc;                  // 0x00
    RefCount_14090BBC0* pRep;               // 0x08

    ~DescPtr_14090BBC0()
    {
        if (pRep)
        {
            if (_InterlockedDecrement(&pRep->nUses) == 0)
            {
                pRep->Destroy();
                if (_InterlockedDecrement(&pRep->nWeaks) == 0)
                    pRep->DeleteThis();
            }
        }
    }
};

// Opens the handle from a shared description of type 3 (its id and argument); false for any other type.
// 0x000000014090BBC0
bool sub_000000014090BBC0(Handle_14090BB60* pHandle, DescPtr_14090BBC0 tDesc)
{
    if (tDesc.pDesc->nType == 3)
        return sub_000000014090BC90(pHandle, tDesc.pDesc->nId, tDesc.pDesc->pArg);
    return false;
}
