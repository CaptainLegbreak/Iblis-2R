// 0x0000000140A17DC0: drains the DXGI info queue into the log ("DXGI: %s (%d)", the severity mapped through a
// table), reusing one growable buffer for the messages, then clears the queue.
extern "C" void* __cdecl memset(void*, int, unsigned long long);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memset, memcpy)

struct Allocator_14088C930;
struct AllocatorFuncs_14088C930
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_14088C930* pAllocator, unsigned long long nSize, unsigned long long nAlign);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_14088C930* pAllocator, void* pMemory);   // 0x20
};
struct Allocator_14088C930
{
    AllocatorFuncs_14088C930* pFuncs;
};
Allocator_14088C930* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is called through its function table here

struct Array_1401048D0
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_0000000140644C80(Array_1401048D0* pArray, unsigned long long nCapacity);   // 0x0000000140644C80

struct ByteBuffer_140A17DC0 : Array_1401048D0
{
    ByteBuffer_140A17DC0() { pData = nullptr; nCount = 0; nCapacity = 0; bNotOwned = 0; }
    ~ByteBuffer_140A17DC0()
    {
        if (!bNotOwned)
        {
            Allocator_14088C930* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pFuncs->pfnFree(pAllocator, pData);
        }
    }
    void Resize(unsigned long long nSize)
    {
        if (nSize < nCount)
        {
            char* pFirst = pData + nSize;
            char* pLast = pData + nCount;
            if (pFirst != pLast)
            {
                unsigned long long nTail = (pData + nCount) - pLast;
                memcpy(pFirst, pLast, nTail);
                nCount = (pFirst - pData) + nTail;
            }
        }
        else if (nSize > nCount)
        {
            sub_0000000140644C80(this, nSize);
            memset(pData + nCount, 0, nSize - nCount);
            nCount = nSize;
        }
    }
};

struct _GUID { unsigned long Data1; unsigned short Data2, Data3; unsigned char Data4[8]; };
extern const _GUID g_00000001417636F8;   // 0x00000001417636F8
extern const unsigned char g_0000000141763748[];   // 0x0000000141763748

struct DXGI_INFO_QUEUE_MESSAGE
{
    _GUID Producer;
    int Category;
    int Severity;
    int ID;
    const char* pDescription;
    unsigned long long DescriptionByteLength;
};

struct IDXGIInfoQueue_140A17DC0
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void SetMessageCountLimit();
    virtual void ClearStoredMessages(_GUID Producer);
    virtual long GetMessageA(_GUID Producer, unsigned long long MessageIndex, DXGI_INFO_QUEUE_MESSAGE* pMessage, unsigned long long* pMessageByteLength);
    virtual void GetNumStoredMessagesAllowedByRetrievalFilters();
    virtual unsigned long long GetNumStoredMessages(_GUID Producer);
};

struct LogTag_140A17DC0
{
    unsigned short nKind;
    int nValue;
};
void* sub_0000000140A154C0(void* p1, unsigned int nLevel, void* p3, LogTag_140A17DC0 tTag, int n5, const char* szFormat, ...);   // 0x0000000140A154C0
// iblis: differs the tag is an 8-byte struct passed by value and the level a byte from the severity table

struct Device_140A17DC0
{
    char pad00[0x08];
    void* pLog;                                 // 0x08
    char pad10[0xF0];
    IDXGIInfoQueue_140A17DC0* pInfoQueue;       // 0x100
};

// 0x0000000140A17DC0
void sub_0000000140A17DC0(Device_140A17DC0* pThis)
{
    if (!pThis->pInfoQueue)
        return;
    unsigned long long nMessages = pThis->pInfoQueue->GetNumStoredMessages(g_00000001417636F8);
    if (!nMessages)
        return;
    ByteBuffer_140A17DC0 tBuffer;
    for (unsigned long long i = 0; i < nMessages; ++i)
    {
        unsigned long long nLength = 0;
        if (pThis->pInfoQueue->GetMessageA(g_00000001417636F8, i, nullptr, &nLength) < 0 || !nLength)
            continue;
        if (tBuffer.nCount < nLength)
            tBuffer.Resize(nLength);
        pThis->pInfoQueue->GetMessageA(g_00000001417636F8, i, reinterpret_cast<DXGI_INFO_QUEUE_MESSAGE*>(tBuffer.pData), &nLength);
        DXGI_INFO_QUEUE_MESSAGE* pMessage = reinterpret_cast<DXGI_INFO_QUEUE_MESSAGE*>(tBuffer.pData);
        LogTag_140A17DC0 tTag;
        tTag.nKind = 1;
        tTag.nValue = 0;
        sub_0000000140A154C0(pThis->pLog, g_0000000141763748[pMessage->Severity], nullptr, tTag, 1, "DXGI: %s (%d)", pMessage->pDescription, pMessage->ID);
    }
    pThis->pInfoQueue->ClearStoredMessages(g_00000001417636F8);
}
