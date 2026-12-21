struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern const char g_000000014179CDC8[];   // 0x000000014179CDC8

struct Command_140D1E260
{
    virtual void Delete(unsigned int nFlags);
};

struct Target_140D1E260
{
    char unk00[0xB8];
    bool bFlag;                             // 0xB8
};

struct Block_57E710 { unsigned long long values[8]; };
struct Queue_57E710 { Block_57E710** map; unsigned long long mapSize, offset, size; };
unsigned long long* sub_000000014057E710(Queue_57E710* self);   // 0x000000014057E710

struct Owner_140D1E260
{
    Target_140D1E260* pTarget;              // 0x00
    char unk08[0x58];
    Queue_57E710 tHistory;                  // 0x60
};

// The entry it records: which owner, and the flag value that undoes the change.
struct FlagCommand_140D1E260
{
    FlagCommand_140D1E260(Owner_140D1E260* p, bool b) : pOwner(p), bValue(b) { pVtbl = g_000000014179CDC8; }
    const void* pVtbl;                      // 0x00
    Owner_140D1E260* pOwner;                // 0x08
    bool bValue;                            // 0x10
};

// Sets the target's flag and, unless told not to, records the change at the front of the history (keeping at most
// ten entries, deleting the oldest ones).
// 0x0000000140D1E260
void sub_0000000140D1E260(Owner_140D1E260* pOwner, bool bValue, bool bNoHistory)
{
    if (pOwner->pTarget)
    {
        pOwner->pTarget->bFlag = bValue;
        if (!bNoHistory)
        {
            void* pMemory = GetAllocator()->Alloc(sizeof(FlagCommand_140D1E260), 0x10);
            FlagCommand_140D1E260* pNew = pMemory ? new (pMemory) FlagCommand_140D1E260(pOwner, !bValue) : nullptr;
            *sub_000000014057E710(&pOwner->tHistory) = (unsigned long long)pNew;
            while (pOwner->tHistory.size > 10)
            {
                Queue_57E710* pQueue = &pOwner->tHistory;
                unsigned long long nLast = pQueue->offset - 1 + pQueue->size;
                Command_140D1E260* pOld = (Command_140D1E260*)pQueue->map[(nLast >> 3) & (pQueue->mapSize - 1)]->values[nLast & 7];
                if (pOld)
                    pOld->Delete(1);
                --pQueue->size;
            }
        }
    }
}
