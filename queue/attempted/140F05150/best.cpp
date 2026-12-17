struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

struct Chunk_140F05150
{
    char unk0x00[0x48];
    unsigned char* pFlags;                  // 0x48
};

struct Store_140F05150
{
    char unk0x00[0x08];
    Chunk_140F05150** ppChunks;             // 0x08
    unsigned int nThreads;                  // 0x10
    char unk0x14[0x04];
    unsigned int nCurrent;                  // 0x18
    char unk0x1C[0x04];
    _RTL_SRWLOCK lock;                      // 0x20
};

// Takes the store's lock shared only when more than one thread uses it.
struct SharedLock_140F05150
{
    Store_140F05150** ppStore;
    explicit SharedLock_140F05150(Store_140F05150** pp) : ppStore(pp)
    {
        if ((*ppStore)->nThreads > 1)
            AcquireSRWLockShared(&(*ppStore)->lock);
    }
    ~SharedLock_140F05150()
    {
        if ((*ppStore)->nThreads > 1)
            ReleaseSRWLockShared(&(*ppStore)->lock);
    }
};

struct World_140F05150
{
    char unk0x000[0x290];
    Store_140F05150* pStore;                // 0x290
};

struct Desc_140F05150
{
    char unk0x000[0x164];
    unsigned char nFlags;                   // 0x164
};

struct Object_140F05150
{
    char unk0x00[0x38];
    int nIndex;                             // 0x38
    char unk0x3C[0x04];
    Desc_140F05150* pDesc;                  // 0x40
    char unk0x48[0x48];
    World_140F05150* pWorld;                // 0x90
    char unk0x98[0x1D];
    unsigned char bFlag;                    // 0xB5
};

// Sets the object's flag and, under the store's shared lock, writes it into bit 0 of the object's slot in the
// current chunk. Only for descriptors with flag 8 and objects that have a slot.
// 0x0000000140F05150
void sub_0000000140F05150(Object_140F05150* pThis, unsigned char bFlag)
{
    if (!(pThis->pDesc->nFlags & 8))
        return;
    pThis->bFlag = bFlag;
    if (pThis->nIndex < 0)
        return;
    Store_140F05150** ppStore = &pThis->pWorld->pStore;
    if ((*ppStore)->nThreads > 1)
        AcquireSRWLockShared(&(*ppStore)->lock);
    Store_140F05150* pStore = pThis->pWorld->pStore;
    unsigned char* pSlot = pStore->ppChunks[pStore->nCurrent]->pFlags + (unsigned int)pThis->nIndex;
    *pSlot = (*pSlot & 0xFE) | bFlag;
    if ((*ppStore)->nThreads > 1)
        ReleaseSRWLockShared(&(*ppStore)->lock);
}
