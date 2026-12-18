// SDebugReader.cpp: destroys the game's debug reader (+0x1AA98): its entries (+0xA0, 0x14051B080), its lock
// (+0x98) and its own pool (+0x00), then returns the reader to the global reader pool (0x142AAF4F0) under that
// pool's lock (0x142AAF588) and clears the pointer.

struct D2LogLockStrc
{
    void* pHandle;
};

struct D2PoolLock;
struct D2Pool;

struct sub_000000014051BE80_Entries
{
    void* pUnk00;
};

struct sub_000000014051BE80_Reader
{
    char tPool[0x98];                                  // +0x00
    D2LogLockStrc tLock;                               // +0x98
    sub_000000014051BE80_Entries tEntries;             // +0xA0
};

struct sub_000000014051BE80_Game
{
    char _unk0x00000[0x1AA98];
    sub_000000014051BE80_Reader* pDebugReader;         // +0x1AA98
};

void sub_000000014051B080(sub_000000014051BE80_Entries* pEntries);   // 0x000000014051B080
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20
void sub_000000014122FAA0(void* pObject);   // 0x000000014122FAA0
void sub_000000014122AD60(D2PoolLock* pLock);   // 0x000000014122AD60
void sub_0000000141230490(D2Pool* pPool, void* pMemory);   // 0x0000000141230490
void sub_000000014122AD90(D2PoolLock* pLock);   // 0x000000014122AD90
extern D2PoolLock g_0000000142AAF588;   // 0x0000000142AAF588
// iblis: differs the reader pool's lock, locked and unlocked here through the pool-lock functions; 0x141C83000 deletes it as a D2LogLockStrc
extern D2Pool g_0000000142AAF4F0;   // 0x0000000142AAF4F0
// iblis: differs the reader pool, freed into here; 0x141C83000 declares it char

// 0x000000014051BE80
void sub_000000014051BE80(sub_000000014051BE80_Game* pGame)
{
    sub_000000014051BE80_Reader* pReader = pGame->pDebugReader;
    sub_000000014051B080(&pReader->tEntries);
    sub_0000000140078D20_DeleteLock(&pReader->tLock);
    sub_000000014122FAA0(pReader);
    sub_000000014122AD60(&g_0000000142AAF588);
    sub_0000000141230490(&g_0000000142AAF4F0, pReader);
    sub_000000014122AD90(&g_0000000142AAF588);
    pGame->pDebugReader = nullptr;
}
