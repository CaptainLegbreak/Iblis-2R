// Runs a callback with a 32 KB scratch arena on the stack: the arena's bounds go in a small header that the caller's slot points at.
struct StackArena_14130AB70
{
    char* pEnd;                         // 0x00
    char* pLimit;                       // 0x08
    char* pBegin;                       // 0x10
    char* pCur;                         // 0x18
};

typedef void (*ArenaCallback_14130AB70)(StackArena_14130AB70** ppArena);

// 0x000000014130AB70
void sub_000000014130AB70(StackArena_14130AB70** ppArena, ArenaCallback_14130AB70 pfnCallback)
{
    char aBuffer[0x8000];
    StackArena_14130AB70 tArena;
    tArena.pCur = aBuffer;
    tArena.pBegin = aBuffer;
    tArena.pLimit = aBuffer + sizeof(aBuffer);
    tArena.pEnd = aBuffer + sizeof(aBuffer);
    *ppArena = &tArena;
    pfnCallback(ppArena);
}
