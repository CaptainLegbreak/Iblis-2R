// Double-buffered stream reader: waits for the pending read, swaps the two buffers, allocates the back buffer
// (0x20000 bytes) on first use, rewinds the stream at its end, then reads the next chunk (at most 0x20000 bytes)
// into the back buffer, synchronously or as a new pending read.
#include <utility>

struct Allocator_140CA6940;
typedef void* (*AllocFn_140CA6940)(Allocator_140CA6940* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140CA6940
{
    void* pfnSlot0;
    AllocFn_140CA6940 pfnAlloc;             // 0x08
};
struct Allocator_140CA6940
{
    AllocatorVtbl_140CA6940* pVtbl;
};
Allocator_140CA6940* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give (as 0x14002CC70)

struct Pending_140CA6940
{
    void* pRequest;
    char aData[8];
};

struct Buffer_140CA6940
{
    void* pData;                            // 0x00
    int nSize;                              // 0x08
    unsigned int nRead;                     // 0x0C
};

class Stream_140CA6940
{
public:
    virtual void Slot0();
    virtual void Read(void* pBuffer, unsigned long long* pSize);                                         // 0x08
    virtual Pending_140CA6940 ReadAsync(void* pBuffer, unsigned int nSize, int nMode, void* pContext);  // 0x10
    virtual void Slot3();
    virtual Pending_140CA6940 Wait(Pending_140CA6940 tPending);                                          // 0x20
    virtual int GetSize();                                                                               // 0x28
    virtual int GetPosition();                                                                           // 0x30
    virtual void Seek(int nPosition);                                                                    // 0x38
};

struct Reader_140CA6940
{
    void* p00;                              // 0x00
    Stream_140CA6940* pStream;              // 0x08
    unsigned int nChunk;                    // 0x10
    Buffer_140CA6940 aBuffers[2];           // 0x18
    Pending_140CA6940 tPending;             // 0x38

    void Pump(bool bSync);
};

// 0x0000000140CA6940
void Reader_140CA6940::Pump(bool bSync)
{
    if (tPending.pRequest)
    {
        Pending_140CA6940 tDone = pStream->Wait(tPending);
        (void)tDone;
    }
    std::swap(aBuffers[1], aBuffers[0]);
    if (!aBuffers[1].pData)
    {
        Allocator_140CA6940* pAllocator = sub_0000000140BB4BD0();
        AllocFn_140CA6940 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        aBuffers[1].pData = pfnAlloc(pAllocator, 0x20000, 0x10);
    }
    if (pStream->GetPosition() - pStream->GetSize() == 0)
    {
        Stream_140CA6940* pRewind = pStream;
        pRewind->Seek(0);
        pRewind->GetSize();
    }
    unsigned int nCount = nChunk;
    aBuffers[1].nSize = pStream->GetSize();
    if (nCount > 0x20000)
        nCount = 0x20000;
    aBuffers[1].nRead = nCount;
    if (bSync)
    {
        tPending = Pending_140CA6940();
        unsigned long long nLength = nCount;
        pStream->Read(aBuffers[1].pData, &nLength);
    }
    else
        tPending = pStream->ReadAsync(aBuffers[1].pData, nCount, 2, nullptr);
}
