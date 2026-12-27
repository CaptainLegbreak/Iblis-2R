struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

struct Pool_15B2CC0;
extern Pool_15B2CC0 g_0000000141D25B40;   // 0x0000000141D25B40
extern _RTL_SRWLOCK g_0000000141D25BD8;   // 0x0000000141D25BD8
extern Pool_15B2CC0 g_0000000141D25BE0;   // 0x0000000141D25BE0
extern _RTL_SRWLOCK g_0000000141D25C78;   // 0x0000000141D25C78
extern Pool_15B2CC0 g_0000000141D25C80;   // 0x0000000141D25C80
extern _RTL_SRWLOCK g_0000000141D25D18;   // 0x0000000141D25D18

struct ByteArray_1400CCAD0
{
    char unk0x00[0x10];
    unsigned int nSize;                     // 0x10
    char unk0x14[0x04];
};
void sub_00000001400CCAD0(ByteArray_1400CCAD0* pArray);   // 0x00000001400CCAD0
extern char g_0000000141D26310[120];   // 0x0000000141D26310

struct OwnedBuffer_140211150;
void sub_0000000140211150(OwnedBuffer_140211150* pBuffer);   // 0x0000000140211150

struct Buffer_1401F71D0
{
    char unk0x00[0x1C0];
    __forceinline ~Buffer_1401F71D0() { sub_0000000140211150((OwnedBuffer_140211150*)this); }
};
struct Level_1401F71D0
{
    char unk0x000[0x1B8];
    Level_1401F71D0* pNext;                 // 0x1B8
};
struct Warp_1401F71D0
{
    char unk0x00[0x48];
    Warp_1401F71D0* pNext;                  // 0x48
};
struct Drlg_1401F71D0
{
    char unk0x000[0x118];
    Warp_1401F71D0* pWarps;                 // 0x118
    char unk0x120[0x10];
    Buffer_1401F71D0 aBuffers[4];           // 0x130
    char unk0x830[0x38];
    Level_1401F71D0* pLevels;               // 0x868
};
void sub_0000000140211440(void* pUnused, Level_1401F71D0* pLevel, int nMode);   // 0x0000000140211440
struct Room
{
    char unk0x00[0xB0];
    Room* pNext;                            // 0xB0
};
void sub_00000001401F7DE0(Room* pRoom);   // 0x00000001401F7DE0
struct Act_1401F71D0
{
    char unk0x00[0x08];
    void* pMemory;                          // 0x08
    char unk0x10[0x08];
    Room* pRooms;                           // 0x18
    unsigned char nAct;                     // 0x20
    char unk0x21[0x4F];
    Drlg_1401F71D0* pDrlg;                  // 0x70
};

static __forceinline void FreeToPool(Pool_15B2CC0* pPool, _RTL_SRWLOCK* pLock, void* p)
{
    AcquireSRWLockExclusive(pLock);
    sub_0000000140B4DDE0(pPool, (char*)p);
    ReleaseSRWLockExclusive(pLock);
}
static __forceinline void FreeMemory(void* p)
{
    sub_000000014075F1C0();
    reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(p);
}
static __forceinline void FreeDrlg(Drlg_1401F71D0* pDrlg)
{
    if (Level_1401F71D0* p = pDrlg->pLevels)
    {
        do
        {
            Level_1401F71D0* const pLevel = p;
            p = p->pNext;
            sub_0000000140211440(nullptr, pLevel, 0);
            FreeToPool(&g_0000000141D25C80, &g_0000000141D25D18, pLevel);
        } while (p);
        pDrlg->pLevels = nullptr;
    }
    if (Warp_1401F71D0* p = pDrlg->pWarps)
    {
        do
        {
            Warp_1401F71D0* const pWarp = p;
            p = p->pNext;
            FreeToPool(&g_0000000141D25BE0, &g_0000000141D25C78, pWarp);
        } while (p);
        pDrlg->pWarps = nullptr;
    }
    pDrlg->~Drlg_1401F71D0();
    FreeToPool(&g_0000000141D25B40, &g_0000000141D25BD8, pDrlg);
}

// The first parameter is never read, and no caller of 0x0000000140211440 sets its first argument.
// Frees an act: its drlg with the levels and warps, its rooms, its memory and the act itself.
// 0x00000001401F71D0
void sub_00000001401F71D0(void* pUnused, Act_1401F71D0* pAct)
{
    const unsigned char nAct = pAct->nAct;
    if (nAct <= 5)
    {
        ((ByteArray_1400CCAD0*)g_0000000141D26310)[nAct].nSize = 0;
        sub_00000001400CCAD0(&((ByteArray_1400CCAD0*)g_0000000141D26310)[nAct]);
    }
    if (pAct->pDrlg)
    {
        FreeDrlg(pAct->pDrlg);
        pAct->pDrlg = nullptr;
    }
    for (Room* p = pAct->pRooms; p;)
    {
        Room* const pNext = p->pNext;
        sub_00000001401F7DE0(p);
        p = pNext;
    }
    if (pAct->pMemory)
    {
        FreeMemory(pAct->pMemory);
        pAct->pMemory = nullptr;
    }
    FreeMemory(pAct);
}
