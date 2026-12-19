// iblis: std:c++17
extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct Handle_14097E700
{
    void* pObject;                      // 0x00
    void* pExtra;                       // 0x08
};

bool sub_000000014097E830(Handle_14097E700* pHandle, long long nId, void* pArg);   // 0x000000014097E830

struct Desc_14097E760
{
    int nType;                              // 0x00
    void* pArg;                             // 0x08
    long long nId;                          // 0x10
};

// The shared owner's reference counts, as the standard library's shared pointer keeps them.
struct RefCount_14097E760
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct DescPtr_14097E760
{
    Desc_14097E760* pDesc;                  // 0x00
    RefCount_14097E760* pRep;               // 0x08

    ~DescPtr_14097E760()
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
// 0x000000014097E760
bool sub_000000014097E760(Handle_14097E700* pHandle, DescPtr_14097E760 tDesc)
{
    if (tDesc.pDesc->nType == 3)
        return sub_000000014097E830(pHandle, tDesc.pDesc->nId, tDesc.pDesc->pArg);
    return false;
}
