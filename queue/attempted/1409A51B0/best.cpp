// 0x00000001409A51B0: drains the DXGI info queue into the log ("DXGI: %s (%d)", the severity mapped through a
// table), reusing one growable buffer for the messages, then clears the queue.
extern "C" void* __cdecl memset(void*, int, unsigned long long);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
#pragma intrinsic(memset, memcpy)

struct Allocator_14081B530;
struct AllocatorFuncs_14081B530
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_14081B530* pAllocator, unsigned long long nSize, unsigned long long nAlign);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(Allocator_14081B530* pAllocator, void* pMemory);   // 0x20
};
struct Allocator_14081B530
{
    AllocatorFuncs_14081B530* pFuncs;
};
Allocator_14081B530* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator is called through its function table here

struct Array_1400E8220
{
    char* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};
void sub_00000001405D5310(Array_1400E8220* pArray, unsigned long long nCapacity);   // 0x00000001405D5310

struct ByteBuffer_1409A51B0 : Array_1400E8220
{
    ByteBuffer_1409A51B0() { pData = nullptr; nCount = 0; nCapacity = 0; bNotOwned = 0; }
    ~ByteBuffer_1409A51B0()
    {
        if (!bNotOwned)
        {
            Allocator_14081B530* pAllocator = sub_0000000140B3AC60();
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
            sub_00000001405D5310(this, nSize);
            memset(pData + nCount, 0, nSize - nCount);
            nCount = nSize;
        }
    }
};

struct _GUID { unsigned long Data1; unsigned short Data2, Data3; unsigned char Data4[8]; };
extern const _GUID g_00000001416764E8;   // 0x00000001416764E8
extern const unsigned char g_00000001416764AC[];   // 0x00000001416764AC

struct DXGI_INFO_QUEUE_MESSAGE
{
    _GUID Producer;
    int Category;
    int Severity;
    int ID;
    const char* pDescription;
    unsigned long long DescriptionByteLength;
};

struct IDXGIInfoQueue_1409A51B0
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

struct LogTag_1409A51B0
{
    unsigned short nKind;
    int nValue;
};
void* sub_00000001409A28B0(void* p1, unsigned int nLevel, void* p3, LogTag_1409A51B0 tTag, int n5, const char* szFormat, ...);   // 0x00000001409A28B0
// iblis: differs the tag is an 8-byte struct passed by value and the level a byte from the severity table

struct Device_1409A51B0
{
    char pad00[0x08];
    void* pLog;                                 // 0x08
    char pad10[0xF0];
    IDXGIInfoQueue_1409A51B0* pInfoQueue;       // 0x100
};

// 0x00000001409A51B0
void sub_00000001409A51B0(Device_1409A51B0* pThis)
{
    if (!pThis->pInfoQueue)
        return;
    unsigned long long nMessages = pThis->pInfoQueue->GetNumStoredMessages(g_00000001416764E8);
    if (!nMessages)
        return;
    ByteBuffer_1409A51B0 tBuffer;
    for (unsigned long long i = 0; i < nMessages; ++i)
    {
        unsigned long long nLength = 0;
        if (pThis->pInfoQueue->GetMessageA(g_00000001416764E8, i, nullptr, &nLength) < 0 || !nLength)
            continue;
        if (tBuffer.nCount < nLength)
            tBuffer.Resize(nLength);
        pThis->pInfoQueue->GetMessageA(g_00000001416764E8, i, reinterpret_cast<DXGI_INFO_QUEUE_MESSAGE*>(tBuffer.pData), &nLength);
        DXGI_INFO_QUEUE_MESSAGE* pMessage = reinterpret_cast<DXGI_INFO_QUEUE_MESSAGE*>(tBuffer.pData);
        LogTag_1409A51B0 tTag;
        tTag.nKind = 1;
        tTag.nValue = 0;
        sub_00000001409A28B0(pThis->pLog, g_00000001416764AC[pMessage->Severity], nullptr, tTag, 1, "DXGI: %s (%d)", pMessage->pDescription, pMessage->ID);
    }
    pThis->pInfoQueue->ClearStoredMessages(g_00000001416764E8);
}
