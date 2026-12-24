// Runs a callback with a 32 KB scratch arena on the stack: the arena's bounds go in a small header that the caller's slot points at.
struct StackArena_141285D40
{
    char* pEnd;                         // 0x00
    char* pLimit;                       // 0x08
    char* pBegin;                       // 0x10
    char* pCur;                         // 0x18
};

typedef void (*ArenaCallback_141285D40)(StackArena_141285D40** ppArena);

// 0x0000000141285D40
void sub_0000000141285D40(StackArena_141285D40** ppArena, ArenaCallback_141285D40 pfnCallback)
{
    char aBuffer[0x8000];
    StackArena_141285D40 tArena;
    tArena.pCur = aBuffer;
    tArena.pBegin = aBuffer;
    tArena.pLimit = aBuffer + sizeof(aBuffer);
    tArena.pEnd = aBuffer + sizeof(aBuffer);
    *ppArena = &tArena;
    pfnCallback(ppArena);
}
