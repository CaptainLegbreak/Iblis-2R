#include "D2Assert.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
};
struct D2ClientStrc;
struct ISession_14030C890
{
    virtual void Slot0();
    virtual void EndGame(unsigned short nGameId, unsigned int nProduct, int nArg, int nSeconds);
};

struct D2GameStrc
{
    char unk0x00[0x08];
    unsigned short nGameId;                 // 0x08
    char unk0x0A[0xFC];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x31];
    D2ClientStrc* pClientList;              // 0x138
    int nClients;                           // 0x140
    int unk0x144;                           // 0x144
    char unk0x148[0x28];
    int frame;                              // 0x170
    char unk0x174[0x5674];
    long long nEmptySince;                  // 0x57E8
    char unk0x57F0[0x13778];
    int bShutDown;                          // 0x18F68
    char unk0x18F6C[0x4C4];
    ISession_14030C890* pSession;           // 0x19430

    ~D2GameStrc();   // 0x00000001400861A0
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    int nState;                             // 0x004
    char unk0x008[0x294];
    int nUnitType;                          // 0x29C
    int nUnitId;                            // 0x2A0
    char unk0x2A4[0x04];
    D2UnitStrc* pPlayer;                    // 0x2A8
    char unk0x2B0[0x30];
    D2GameStrc* pGame;                      // 0x2E0
    char unk0x2E8[0x04];
    int nSaveFailures;                      // 0x2EC
    char unk0x2F0[0x08];
    void* unk0x2F8;                         // 0x2F8
    char unk0x300[0x210];
    unsigned int dwFlags;                   // 0x510
    char unk0x514[0x144];
    D2ClientStrc* pListNext;                // 0x658
};
D2UnitStrc* sub_00000001403772D0(D2GameStrc* pGame, int nUnitType, int nUnitGUID);   // 0x00000001403772D0
int sub_000000014033C100(D2UnitStrc* pUnit, D2UnitStrc* pPlayer, int bForce);   // 0x000000014033C100
void sub_000000014030A120(D2GameStrc* pGame, D2ClientStrc* pClient);   // 0x000000014030A120
void sub_0000000140309C20(unsigned long long nKey, D2GameStrc* pGame);   // 0x0000000140309C20

// A game of the table, in a chain of its bucket.
struct GameNode_14030C890
{
    GameNode_14030C890* pNext;              // 0x00
    unsigned long long nKey;                // 0x08
    D2GameStrc tGame;                       // 0x10
};

struct GameMap_14030C890
{
    unsigned long long nBuckets;            // 0x00
    GameNode_14030C890** pBuckets;          // 0x08
    unsigned long long nSize;               // 0x10

    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
    GameNode_14030C890** GetBucket(unsigned long long nKey) const { return &pBuckets[Hash(nKey) & (nBuckets - 1)]; }

    __forceinline GameNode_14030C890* Find(GameNode_14030C890** ppBucket, unsigned long long nKey) const
    {
        GameNode_14030C890** ppSlot = ppBucket;
        for (GameNode_14030C890* pNode = *ppSlot; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppSlot = &pNode->pNext;
        return *ppSlot;
    }
    __forceinline void Erase(GameNode_14030C890** ppBucket, GameNode_14030C890* pErased)
    {
        GameNode_14030C890** ppLink = ppBucket;
        for (GameNode_14030C890* pNode = *ppLink; pNode;)
        {
            GameNode_14030C890* pNext = pNode->pNext;
            if (pNode == pErased)
            {
                pNode->tGame.~D2GameStrc();
                sub_0000000140BB4BD0()->Free(pNode);
                *ppLink = pNext;
                --nSize;
                break;
            }
            ppLink = &pNode->pNext;
            pNode = pNext;
        }
    }
};
extern GameMap_14030C890* g_0000000141EDBBD0;   // 0x0000000141EDBBD0
// Finds a game by its key. Defined here because the link knew that it leaves the table's address alone.
// 0x000000014030CBC0
static __declspec(noinline) void* sub_000000014030CBC0(unsigned long long nKey)
{
    GameMap_14030C890* pMap = g_0000000141EDBBD0;
    if (!pMap || !pMap->pBuckets)
        return nullptr;
    GameNode_14030C890* pNode = pMap->Find(pMap->GetBucket(nKey), nKey);
    if (!pNode)
        return nullptr;
    return &pNode->tGame;
}

// The keys of the games that run; 0 and -1 mark free places.
extern unsigned long long g_0000000141EDBBE0[1024];   // 0x0000000141EDBBE0

__forceinline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* pClient)
{
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

inline GameMap_14030C890* GetGameMap() { return g_0000000141EDBBD0; }

inline void GAME_RemoveGame(unsigned long long nKey)
{
    if (!GetGameMap())
        return;
    if (!GetGameMap()->pBuckets)
        return;
    GameNode_14030C890** ppBucket = GetGameMap()->GetBucket(nKey);
    GameNode_14030C890* pNode = GetGameMap()->Find(ppBucket, nKey);
    if (!pNode)
        return;
    D2GameStrc* pGame = &pNode->tGame;
    pGame->pSession->EndGame(pGame->nGameId, pGame->nItemsTxtVersion == 1 ? 'D2DV' : 'D2XP', pGame->unk0x144, pGame->frame / 25);
    sub_0000000140309C20(nKey, pGame);
    GetGameMap()->Erase(ppBucket, pNode);
}

// Saves the characters whose turn it is, updates every client, and takes down the games that have been empty for five
// minutes or are to shut down.
// 0x000000014030C890
void sub_000000014030C890(unsigned int nTickCount)
{
    int i = 0;
    for (const unsigned long long* pKey = g_0000000141EDBBE0; i < 1024; ++pKey, ++i)
    {
        const unsigned long long nKey = *pKey;
        if (nKey + 1 <= 1)
            continue;
        D2GameStrc* pGame = static_cast<D2GameStrc*>(sub_000000014030CBC0(nKey));
        if (!pGame)
            continue;
        D2ClientStrc* pNext;
        for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pNext)
        {
            pNext = pClient->pListNext;
            if (pClient->nState == 4)
            {
                void* pSave = pClient->unk0x2F8;
                int bForce = 0;
                D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient);
                if (pPlayer)
                {
                    if (pSave && pClient->nSaveFailures >= 10)
                        bForce = 1;
                    if (pClient->nSaveFailures >= 20)
                        bForce = 1;
                    D2_ASSERT(pPlayer->dwUnitType == 0);
                    if (sub_000000014033C100(pPlayer, pPlayer, bForce))
                        pClient->nSaveFailures = 0;
                }
            }
            sub_000000014030A120(pGame, pClient);
        }
        if (pGame->nClients == 0)
        {
            if (!pGame->nEmptySince)
                pGame->nEmptySince = nTickCount;
            const int bExpired = nTickCount - pGame->nEmptySince > 300000;
            if (bExpired | pGame->bShutDown)
                GAME_RemoveGame(nKey);
        }
        else
            pGame->nEmptySince = 0;
    }
}
