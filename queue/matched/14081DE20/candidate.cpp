// iblis: std:c++17
struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Message_14081DE20
{
    int n00;                                // 0x00
    int nSize;                              // 0x04
    unsigned long long n08;                 // 0x08
    unsigned long long n10;                 // 0x10
    unsigned char aData[1];                 // 0x18
};

struct Pool_14081CC00
{
    void* sub_000000014081CC00();   // 0x000000014081CC00
};

// A pool of fixed-size blocks (0x60 bytes).
struct Pool_14081DE20
{
    int nTaken;                             // 0x00
    int nFree;                              // 0x04
    char unk08[0x10 - 0x08];
    CRITICAL_SECTION tLock;                 // 0x10
    Pool_14081CC00* pBlocks;              // 0x38
    char unk40[0x60 - 0x40];

    __forceinline Message_14081DE20* Take()
    {
        EnterCriticalSection(&tLock);
        --nFree;
        ++nTaken;
        Message_14081DE20* pMessage = (Message_14081DE20*)pBlocks->sub_000000014081CC00();
        LeaveCriticalSection(&tLock);
        return pMessage;
    }
};

struct Messages_14081DE20
{
    char unk000[0x130];
    Pool_14081DE20 tSmall;                  // 0x130  up to 0x200 bytes
    Pool_14081DE20 tMedium;                 // 0x190  up to 0x800 bytes
    Pool_14081DE20 tLarge;                  // 0x1F0  up to 0x2000 bytes

    __forceinline Message_14081DE20* Allocate(unsigned int nBytes)
    {
        if (nBytes <= 0x200)
            return tSmall.Take();
        if (nBytes <= 0x800)
            return tMedium.Take();
        if (nBytes <= 0x2000)
            return tLarge.Take();
        return (Message_14081DE20*)sub_0000000140BB4BD0()->Allocate(nBytes, 0x10);
    }
    Message_14081DE20* Create(const void* pData, int nSize);
};

// Makes a message holding a copy of the data, from the smallest pool that fits or else the heap.
// 0x000000014081DE20
Message_14081DE20* Messages_14081DE20::Create(const void* pData, int nSize)
{
    Message_14081DE20* pMessage = Allocate(nSize + 0x18);
    pMessage->nSize = nSize;
    pMessage->n00 = 0;
    pMessage->n10 = 0;
    pMessage->n08 = 0;
    memcpy(pMessage->aData, pData, nSize);
    return pMessage;
}
