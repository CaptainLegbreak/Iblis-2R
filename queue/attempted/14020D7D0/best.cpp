// 0x000000014020D7D0  (converted draft)
// Converted by tools/codex_convert.py from Iblis-Codex's FOG_AllocPool (1.14d 0x0040B430, Source/Fog/Src/ErrorManager.cpp).
// Struct layouts are Codex's made x64 (memory pool removed): a prediction an EQUAL match proves.
#include "D2Assert.h"

struct D2CriticalSectionStrc;
struct D2MemPoolBlockStrc;
struct D2MemPoolRecStrc;
struct D2PoolRecordStrc;
struct D2PoolSystemStrc;

struct D2CriticalSectionStrc
{
    void* pDebugInfo;
    long nLockCount;
    long nRecursionCount;
    void* hOwningThread;
    void* hLockSemaphore;
    unsigned long nSpinCount;
};
struct D2MemPoolRecStrc
{
    D2CriticalSectionStrc tLock;
    int nBlockSize;
    int nBlocksPerChunk;
    int nChunkSize;
    int nBlocks;
    D2MemPoolBlockStrc* pFirstBlock;
    D2MemPoolBlockStrc* pLastBlock;
};
struct D2PoolSystemStrc
{
    int bFreePoolAlloc;
    D2CriticalSectionStrc tLock;
    int nPools;
    D2MemPoolRecStrc aPools[40];
    int nPoolBlocks;
    int nMaxPoolBlocks;
    D2PoolRecordStrc* pRecords;
    int* apLargeBlocks[1023];
    int nCount;
    char szName[32];
};


void* ERRORMANAGER_PoolAlloc(D2PoolSystemStrc* pSystem, int nSize, const char* szFile, int nLine);   // TODO: D2R address
void ERRORMANAGER_RaiseErrorReport(int nType, const char* szFile, int nLine, const char* szFormat, ...);   // TODO: D2R address
extern int gbUsePools;   // TODO: D2R address



// 0x000000014020D7D0
void* FOG_AllocPool(int nSize, const char* szFile, int nLine, int n0)
{
    void* pMemory = ERRORMANAGER_PoolAlloc(gbUsePools ? nullptr : 0, nSize, szFile, nLine);
    if (!pMemory)
    {
        ERRORMANAGER_RaiseErrorReport(2, szFile, nLine, "");
    }
    return pMemory;
}
