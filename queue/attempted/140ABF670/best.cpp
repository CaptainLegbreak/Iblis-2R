#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Span_140ABF670
{
    unsigned int offset;                    // 0x00
    unsigned int size;                      // 0x04
};

struct Mat4_140ACF8D0
{
    float m[16];
};

struct Vec4_140ACF8D0
{
    float v[4];
};

class RefCounted_140ABF670
{
public:
    virtual void Slot0();
    virtual void OnZeroRef();

    void AddRef() { _InterlockedExchangeAdd(&nRefs, 1); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            OnZeroRef();
    }

    long volatile nRefs;                    // 0x08
};

// A request for a range of an archive.
class Job_140ACF8D0 : public RefCounted_140ABF670
{
public:
    void* GetHandle() const { return pHandle; }
    void SetHighPriority() { bHighPriority = true; }

    char pad10[0x08];
    void* pHandle;                          // 0x18
    char pad20[0xC0];
    bool bHighPriority;                     // 0xE0
};

struct JobPtr_140ABF670
{
    Job_140ACF8D0* p;                       // 0x00

    ~JobPtr_140ABF670()
    {
        p->Release();
    }
};

struct JobRef_140ABF670
{
    JobPtr_140ABF670 tJob;                  // 0x00
    void** ppSlot;                          // 0x08

    ~JobRef_140ABF670()
    {
        if (ppSlot)
            *ppSlot = nullptr;
    }

    Job_140ACF8D0* operator->() const { return tJob.p; }
    Job_140ACF8D0& operator*() const { return *tJob.p; }
    Job_140ACF8D0* Get() const { return tJob.p; }
};

struct Queue_140ABF670
{
    JobRef_140ABF670 sub_0000000140AC00D0(void (*pfnDone)(), void* pContext);   // 0x0000000140AC00D0
};

struct Client_140ABF670
{
    void* unk0x00;                          // 0x00
    Queue_140ABF670 tQueue;                 // 0x08
};

struct FileReadState_140ABF670;

// One range of the file under way.
struct Download_140ABF670
{
    FileReadState_140ABF670* pOwner = nullptr;   // 0x00
    Span_140ABF670 eSpan;                   // 0x08
    Span_140ABF670 cSpan;                   // 0x10
    char* pBuffer = nullptr;                // 0x18
    void* p20 = nullptr;                    // 0x20
    void* pHandle = nullptr;                // 0x28
    bool b30 = false;                       // 0x30
};

class IAllocator_140AA1BC0;

struct SocketArray_140ACA350
{
    IAllocator_140AA1BC0* pAllocator;       // 0x00
    // iblis: differs the array holds downloads here
    Download_140ABF670** pData;             // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    void Add(Download_140ABF670* const& pItem);
};
void sub_0000000140AA1BC0(SocketArray_140ACA350* pArray, unsigned int nMinCapacity);   // 0x0000000140AA1BC0

inline void SocketArray_140ACA350::Add(Download_140ABF670* const& pItem)
{
    if (nSize == nCapacity)
        sub_0000000140AA1BC0(this, nSize + 1);
    pData[nSize] = pItem;
    ++nSize;
}

struct Entry_140AC2680;
struct Object_140AC2680
{
    char unknown[16];
    Entry_140AC2680* entries;
    unsigned count;
};
struct Range_140AC2680;
unsigned char sub_0000000140AC2680(Object_140AC2680* self, const Range_140AC2680* request, Range_140AC2680* output);   // 0x0000000140AC2680

struct Archive_140ABF670
{
    char unk0x00[0x20];
    Object_140AC2680* pBlocks;              // 0x20
};

struct sub_0000000140B4D810_Object
{
    char aData[0x98];
};
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60

struct FileReadState_140ABF670
{
    char unk0x00[0x10];
    Client_140ABF670* pClient;              // 0x10
    char unk0x18[0x40];
    char aHost[0x10];                       // 0x58
    unsigned int cSize;                     // 0x68
    char unk0x6C[0x51];
    bool bHighPriority;                     // 0xBD
    char unk0xBE[0x12];
    char* pCBuffer;                         // 0xD0
    Archive_140ABF670* pDecoder;            // 0xD8
    char unk0xE0[0x0C];
    unsigned int nAlignedOffset;            // 0xEC
    char unk0xF0[0x40];
    sub_0000000140B4D810_Object tPool;      // 0x130
    SocketArray_140ACA350 tDownloads;       // 0x1C8
    char unk0x1E0[0x20];
    Vec4_140ACF8D0 tCdnArchiveKey;          // 0x200
    void* p210;                             // 0x210
    int n218;                               // 0x218
    int n21C;                               // 0x21C

    Object_140AC2680* Blocks() const { return pDecoder ? pDecoder->pBlocks : nullptr; }
};

void sub_0000000140ABF290();   // 0x0000000140ABF290
void sub_0000000140ACF8D0(Job_140ACF8D0* pThis, const Mat4_140ACF8D0* pTransform, const Vec4_140ACF8D0* pColor,
    void* pA8, void** ppB0, void** ppB8, void* pC0, void* pUnused, int nD0, void* pD8);   // 0x0000000140ACF8D0

// Starts the download of one range of the file: works out which part of the packed data holds it and queues a request
// that writes into the packed buffer (async_file_read_state.cpp).
// 0x0000000140ABF670
void sub_0000000140ABF670(FileReadState_140ABF670* pState, const Span_140ABF670& span)
{
    Download_140ABF670* pDownload = new (sub_0000000140B4DC60(&pState->tPool)) Download_140ABF670();
    pState->tDownloads.Add(pDownload);
    pDownload->pOwner = pState;
    pDownload->eSpan = span;
    if (pState->pDecoder)
        sub_0000000140AC2680(pState->pDecoder->pBlocks, (const Range_140AC2680*)&pDownload->eSpan,
            (Range_140AC2680*)&pDownload->cSpan);
    else
        pDownload->cSpan = Span_140ABF670{0, pState->cSize};
    const unsigned int nWriteOffset = pDownload->cSpan.offset - pState->nAlignedOffset;
    pDownload->pBuffer = pState->pCBuffer + nWriteOffset;
    JobRef_140ABF670 tJob = pState->pClient->tQueue.sub_0000000140AC00D0(sub_0000000140ABF290, pDownload);
    Job_140ACF8D0* const pJob = tJob.Get();
    pDownload->pHandle = pJob->GetHandle();
    if (pState->bHighPriority)
        pJob->SetHighPriority();
    sub_0000000140ACF8D0(pJob, (const Mat4_140ACF8D0*)pState->aHost, &pState->tCdnArchiveKey, pState->p210,
        (void**)&pDownload->eSpan, (void**)&pDownload->cSpan, pState->Blocks(), nullptr, pState->n21C,
        pDownload->pBuffer);
}
