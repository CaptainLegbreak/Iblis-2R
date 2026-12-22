typedef unsigned long long size_t;
void* sub_0000000140B751A0(void* pContext, void* pSlot, void* pData, size_t nOffset, int nSize, void (*pfnCallback)(), void* pUser);   // 0x0000000140B751A0

struct IAllocator_140B6B170
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct Queue_140B6B170
{
    char unk0x00[0x20];
    void* pContext;                         // 0x20
};

struct System_140B6B170
{
    IAllocator_140B6B170* pAllocator;       // 0x00
    char unk0x08[0xA28 - 0x08];
    Queue_140B6B170* pQueue;                // 0xA28
};

struct Reader_140B6B170
{
    System_140B6B170* pSystem;              // 0x00
    void* pFile;                            // 0x08
    char unk0x10[0x08];
    char aSlot[8];                          // 0x18
    void* pRequest;                         // 0x20
    char* pBuffer;                          // 0x28
    char* pData;                            // 0x30: end of the file's bytes
    char* pLimit;                           // 0x38: end of the buffer
};

int sub_0000000140B6B950(Reader_140B6B170* pReader, unsigned int* pSize);   // 0x0000000140B6B950

// Waits until the file's size is known, then allocates a buffer of that size plus 0xFFFF0 bytes and queues
// the read of the whole file into it. False when no file is open.
// 0x0000000140B6B170
bool sub_0000000140B6B170(Reader_140B6B170* pReader)
{
    unsigned int nSize;
    int nState;
    do
        nState = sub_0000000140B6B950(pReader, &nSize);
    while (nState != 3 && nState != 0);
    if (pReader->pFile)
    {
        unsigned int nFileSize = nSize;
        unsigned int nCapacity = nFileSize + 0xFFFF0;
        char* pBuffer = (char*)pReader->pSystem->pAllocator->Alloc(nCapacity, 16);
        pReader->pBuffer = pBuffer;
        pReader->pData = pBuffer + nFileSize;
        pReader->pLimit = pBuffer + nCapacity;
        void* pContext = pReader->pSystem->pQueue->pContext;
        pReader->pRequest = sub_0000000140B751A0(pContext, pReader->aSlot, pBuffer, 0, nFileSize, 0, 0);
        return true;
    }
    return false;
}
