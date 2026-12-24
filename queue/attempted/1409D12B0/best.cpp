// 0x00000001409D12B0  logs one stored D3D11 debug message: reads it from the info queue into a stack buffer of the
// reported size and writes "D3D11: <text> (<id>)" at the severity mapped from the message.

#include <malloc.h>

void* sub_00000001409A28B0(void* p1, void* p2, void* p3, void* p4, int n5, void* p6, ...);   // 0x00000001409A28B0

extern const unsigned char g_00000001416764AC[];   // 0x00000001416764AC

struct D3D11Message_1409D12B0
{
    int Category;                           // 0x00
    unsigned int Severity;                  // 0x04
    int ID;                                 // 0x08
    const char* pDescription;               // 0x10
    unsigned long long DescriptionByteLength;   // 0x18
};

struct InfoQueue_1409D12B0
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void SetMessageCountLimit();
    virtual void ClearStoredMessages();
    virtual long GetMessageW(unsigned long long nIndex, D3D11Message_1409D12B0* pMessage, unsigned long long* pLength);
};

struct Logger_1409D12B0
{
    void* pUnknown00;                       // 0x00
    void* pLog;                             // 0x08
    char aUnknown010[0x288 - 0x10];
    InfoQueue_1409D12B0* pInfoQueue;        // 0x288
};

struct LogTag_1409D12B0
{
    short nKind;
    int nValue;
};

struct LogMessage_1409D12B0
{
    unsigned long long* pLength;            // 0x00
    Logger_1409D12B0* pLogger;              // 0x08
    unsigned long long* pIndex;             // 0x10

    void operator()() const;
};

// 0x00000001409D12B0
void LogMessage_1409D12B0::operator()() const
{
    D3D11Message_1409D12B0* pMessage = (D3D11Message_1409D12B0*)_alloca(*pLength);
    pLogger->pInfoQueue->GetMessageW(*pIndex, pMessage, pLength);
    LogTag_1409D12B0 tTag;
    tTag.nKind = 1;
    tTag.nValue = 0;
    sub_00000001409A28B0(pLogger->pLog, (void*)(unsigned long long)g_00000001416764AC[pMessage->Severity], nullptr,
        *(void**)&tTag, 1, (void*)"D3D11: %s (%d)", pMessage->pDescription, pMessage->ID);
}
