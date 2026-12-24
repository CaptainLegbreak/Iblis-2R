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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

extern const char g_00000001416AF6D8[];   // 0x00000001416AF6D8

struct Command_140C9B650
{
    virtual void Delete(unsigned int nFlags);
};

struct Target_140C9B650
{
    char unk00[0xB8];
    bool bFlag;                             // 0xB8
};

struct Block_57E710 { unsigned long long values[8]; };
struct Queue_57E710 { Block_57E710** map; unsigned long long mapSize, offset, size; };
unsigned long long* sub_000000014050FD00(Queue_57E710* self);   // 0x000000014050FD00

struct Owner_140C9B650
{
    Target_140C9B650* pTarget;              // 0x00
    char unk08[0x58];
    Queue_57E710 tHistory;                  // 0x60
};

// The entry it records: which owner, and the flag value that undoes the change.
struct FlagCommand_140C9B650
{
    FlagCommand_140C9B650(Owner_140C9B650* p, bool b) : pOwner(p), bValue(b) { pVtbl = g_00000001416AF6D8; }
    const void* pVtbl;                      // 0x00
    Owner_140C9B650* pOwner;                // 0x08
    bool bValue;                            // 0x10
};

// Sets the target's flag and, unless told not to, records the change at the front of the history (keeping at most
// ten entries, deleting the oldest ones).
// 0x0000000140C9B650
void sub_0000000140C9B650(Owner_140C9B650* pOwner, bool bValue, bool bNoHistory)
{
    if (pOwner->pTarget)
    {
        pOwner->pTarget->bFlag = bValue;
        if (!bNoHistory)
        {
            void* pMemory = GetAllocator()->Alloc(sizeof(FlagCommand_140C9B650), 0x10);
            FlagCommand_140C9B650* pNew = pMemory ? new (pMemory) FlagCommand_140C9B650(pOwner, !bValue) : nullptr;
            *sub_000000014050FD00(&pOwner->tHistory) = (unsigned long long)pNew;
            while (pOwner->tHistory.size > 10)
            {
                Queue_57E710* pQueue = &pOwner->tHistory;
                unsigned long long nLast = pQueue->offset - 1 + pQueue->size;
                Command_140C9B650* pOld = (Command_140C9B650*)pQueue->map[(nLast >> 3) & (pQueue->mapSize - 1)]->values[nLast & 7];
                if (pOld)
                    pOld->Delete(1);
                --pQueue->size;
            }
        }
    }
}
