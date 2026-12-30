extern "C" void* __cdecl memcpy(void* pTo, const void* pFrom, unsigned long long nSize);
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
extern const char* g_0000000141C2D560[];   // 0x0000000141C2D560

struct Queue_140AEA220
{
    char pad00[8];
    char tEvents[1];                        // 0x08
};
struct Owner_140AEA220
{
    char pad000[0xA28];
    Queue_140AEA220* pQueue;                // 0xA28
};
struct Location_140AEA140
{
    unsigned long long nOffset;             // 0x00
    unsigned int nIndex;                    // 0x08
};
// The buffer of a reallocated key: its 30 byte header, then the data.
struct Buffer_140AEA140
{
    unsigned char aHeader[30];              // 0x00
    unsigned char aData[1];                 // 0x1E
};
struct Write_140AEA220
{
    Owner_140AEA220* pOwner;                // 0x00
    unsigned char aKey[16];                 // 0x08
    const void* pPart;                      // 0x18
    unsigned long long nPartOffset;         // 0x20
    unsigned int nPartSize;                 // 0x28
    char pad2C[4];
    Location_140AEA140 tLocation;           // 0x30
    char pad40[0x20];
    Buffer_140AEA140* pFile;              // 0x60
};
// noalias: the original leaves with a tail jump although the call got a local's address, so the link knew that the callee
// doesn't keep it.
__declspec(noalias) unsigned int sub_0000000140AE7770(void* pTable, void* pEvent, int* pValue, int nMode);   // 0x0000000140AE7770
bool sub_0000000140AEB1E0(unsigned char* pHeader, unsigned int nSize, const unsigned char* pKey, const Location_140AEA140* pLocation, unsigned char nKind);   // 0x0000000140AEB1E0
void sub_0000000140AEA220(Write_140AEA220* pWrite);   // 0x0000000140AEA220

// A handle passed by value.
struct Handle_140AEA140
{
    void* p;
};
// Fetches the result of a finished read.
__forceinline unsigned int GetResult(Queue_140AEA220* pQueue, Handle_140AEA140 pEvent, int* pBytes, int nMode)
{
    return sub_0000000140AE7770(pQueue->tEvents, pEvent.p, pBytes, nMode);
}

// The read of a key that is being reallocated is over: puts the new header and the read part into the buffer and queues its write.
// 0x0000000140AEA140
void sub_0000000140AEA140(Write_140AEA220* pWrite, void* pUnused, Handle_140AEA140 pEvent)
{
    int nBytes = 0;
    const unsigned int nError = GetResult(pWrite->pOwner->pQueue, pEvent, &nBytes, 0);
    if (nError != 0)
        sub_0000000140B57020("casc", 4, "<>", 0, "Async read for key reallocation failed. Error: %s", g_0000000141C2D560[nError]);
    if (!sub_0000000140AEB1E0(pWrite->pFile->aHeader, 30, pWrite->aKey, &pWrite->tLocation, 0))
        sub_0000000140B57020("casc", 4, "<>", 0, "Failed to serialize reconstruction header.");
    memcpy(pWrite->pFile->aData + pWrite->nPartOffset, pWrite->pPart, pWrite->nPartSize);
    sub_0000000140AEA220(pWrite);
}
