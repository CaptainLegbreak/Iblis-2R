// Queues a request keyed by a handle with fixed options.
struct Key_140A30D10
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_140A30D10
{
    unsigned char nKind;
    unsigned char nFirst;
    unsigned char nSecond;
    int nIndex;
};

struct Request_140A30D10
{
    Key_140A30D10 tKey;
    Options_140A30D10 tOptions;
};

inline Request_140A30D10 MakeRequest(void* pHandle, unsigned long long nVersion, unsigned char nKind, unsigned char nFirst, unsigned char nSecond)
{
    Request_140A30D10 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = nVersion;
    tRequest.tOptions.nKind = nKind;
    tRequest.tOptions.nFirst = nFirst;
    tRequest.tOptions.nSecond = nSecond;
    tRequest.tOptions.nIndex = -1;
    return tRequest;
}

class Queue_140A30A60
{
public:
    char aPad0[0x18];
};

struct OverrideRecord_140A60560;
void sub_0000000140A60560(Queue_140A30A60* pQueue, const OverrideRecord_140A60560* pRequest);   // 0x0000000140A60560

class Owner_140A30D10
{
public:
    void Enqueue(void* pHandle, unsigned long long nVersion);

    char aPad0[0x18];
    Queue_140A30A60 tQueue;
};

// 0x0000000140A30D10
void Owner_140A30D10::Enqueue(void* pHandle, unsigned long long nVersion)
{
    Request_140A30D10 tRequest = MakeRequest(pHandle, nVersion, 12, 0x80, 0x80);
    sub_0000000140A60560(&tQueue, reinterpret_cast<const OverrideRecord_140A60560*>(&tRequest));
}
