// iblis: std:c++17
#include "D2Assert.h"
#include <string.h>

// A stream of bits over a buffer.
struct BitBuffer_1402C4EF0
{
    unsigned char* pBuffer;                 // 0x00
    unsigned long long nBits;               // 0x08
    unsigned long long nPos;                // 0x10
    unsigned long long nCache;              // 0x18
    int nCacheBits;                         // 0x20
};
// Which introductions of the townspeople a player has heard, for one difficulty.
struct PlayerIntro_1402C4EF0
{
    BitBuffer_1402C4EF0* pQuestIntro;       // 0x00
    BitBuffer_1402C4EF0* pNpcIntro;         // 0x08
};
struct D2PlayerDataStrc
{
    char unk0x00[0xA8];
    PlayerIntro_1402C4EF0* apIntro[3];      // 0xA8
    int nC0;                                // 0xC0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 0x04];
    D2PlayerDataStrc* pPlayerData;          // 0x10
};
struct D2GameStrc;

struct Allocator_1402C4EF0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);   // +0x08
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0
struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0

template<class T> inline T* AllocateZeroed(unsigned long long nAlign, unsigned long long nSize = sizeof(T))
{
    sub_000000014075F1C0();
    T* p = static_cast<T*>(reinterpret_cast<Allocator_1402C4EF0*>(&allocator)->Allocate(nSize, nAlign));
    memset(p, 0, nSize);
    return p;
}

inline void BITMANIP_Initialize(BitBuffer_1402C4EF0* pBits, unsigned char* pBuffer, unsigned long long nBytes)
{
    D2_ASSERT(pBits);
    pBits->pBuffer = pBuffer;
    pBits->nBits = nBytes * 8;
    pBits->nPos = 0;
    pBits->nCache = 0;
    pBits->nCacheBits = 0;
}

__forceinline BitBuffer_1402C4EF0* CreateBits()
{
    BitBuffer_1402C4EF0* pBits = AllocateZeroed<BitBuffer_1402C4EF0>(16);
    unsigned char* pBuffer = AllocateZeroed<unsigned char>(1, 8);
    BITMANIP_Initialize(pBits, pBuffer, 8);
    return pBits;
}

__forceinline PlayerIntro_1402C4EF0* PLRINTRO_Create()
{
    PlayerIntro_1402C4EF0* pIntro = AllocateZeroed<PlayerIntro_1402C4EF0>(16);
    pIntro->pQuestIntro = CreateBits();
    pIntro->pNpcIntro = CreateBits();
    return pIntro;
}

// Gives a player the records of the introductions it has heard, one for each difficulty.
// 0x00000001402C4EF0
void sub_00000001402C4EF0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    D2PlayerDataStrc* pPlayerData = pUnit->pPlayerData;
    if (!pPlayerData)
        return;
    for (int i = 0; i < 3; ++i)
        pPlayerData->apIntro[i] = PLRINTRO_Create();
    pPlayerData->nC0 = 0;
}
