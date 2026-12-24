typedef unsigned long long size_t;
extern void* g_0000000141CFBE88;   // 0x0000000141CFBE88
void* sub_0000000140AFB230(void* pContext, void* pSlot, void* pData, size_t nOffset, int nSize, void (*pfnCallback)(), void* pUser);   // 0x0000000140AFB230
struct Files_140AFB8B0
{
    unsigned char sub_0000000140AFB8B0(unsigned long long nId, unsigned int* pTransferred);   // 0x0000000140AFB8B0
};

struct Stream_140AAF910
{
    char unk0x00[0x138];
    char aSlot[8];                          // 0x138
    size_t nOffset;                         // 0x140
};

// Queues the data at the stream's current offset, waits for it, writes back the amount handled and advances the offset; true on success.
// 0x0000000140AAF910
bool sub_0000000140AAF910(Stream_140AAF910* pStream, void* pData, size_t* pSize)
{
    void* pRequest = sub_0000000140AFB230(g_0000000141CFBE88, pStream->aSlot, pData, pStream->nOffset, (int)*pSize, 0, 0);
    int nDone = 0;
    bool bFailed = ((Files_140AFB8B0*)g_0000000141CFBE88)->sub_0000000140AFB8B0((unsigned long long)pRequest, (unsigned int*)&nDone);
    *pSize = (unsigned int)nDone;
    pStream->nOffset += (unsigned int)nDone;
    return !bFailed;
}
