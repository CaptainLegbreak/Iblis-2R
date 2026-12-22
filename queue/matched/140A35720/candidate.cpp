// Queues a request keyed by a handle with fixed options.
struct Key_140A35720
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_140A35720
{
    unsigned char nKind;
    unsigned char nFirst;
    unsigned char nSecond;
    int nIndex;
};

struct Request_140A35720
{
    Key_140A35720 tKey;
    Options_140A35720 tOptions;
};

inline Request_140A35720 MakeRequest(void* pHandle, unsigned char nKind, unsigned char nFirst, unsigned char nSecond)
{
    Request_140A35720 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = 0;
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

class Owner_140A35720
{
public:
    void Enqueue(void* pHandle);

    char aPad0[0x38];
    Queue_140A30A60 tQueue;
};

// 0x0000000140A35720
void Owner_140A35720::Enqueue(void* pHandle)
{
    Request_140A35720 tRequest = MakeRequest(pHandle, 7, 0x80, 0x80);
    sub_0000000140A60560(&tQueue, reinterpret_cast<const OverrideRecord_140A60560*>(&tRequest));
}
