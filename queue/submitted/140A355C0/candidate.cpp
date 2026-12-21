// Queues a request keyed by a handle with the given options.
struct Key_140A355C0
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_140A355C0
{
    unsigned char bKind;
    bool bFirst;
    bool bSecond;
    int nIndex;
};

struct Request_140A355C0
{
    Key_140A355C0 tKey;
    Options_140A355C0 tOptions;
};

inline Request_140A355C0 MakeRequest(void* pHandle, unsigned char bKind, bool bFirst, bool bSecond)
{
    Request_140A355C0 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = 0;
    tRequest.tOptions.bKind = bKind;
    tRequest.tOptions.bFirst = bFirst;
    tRequest.tOptions.bSecond = bSecond;
    tRequest.tOptions.nIndex = -1;
    return tRequest;
}

class Queue_140A355C0
{
public:
    char aPad0[0x38];
};

void sub_0000000140A60560(Queue_140A355C0* pQueue, const Request_140A355C0* pRequest);   // 0x0000000140A60560
// iblis: differs the queue is typed through its own owner here

class Owner_140A355C0
{
public:
    void Enqueue(void* pHandle, bool bFirst, bool bSecond);

    char aPad0[0x38];
    Queue_140A355C0 tQueue;
};

// 0x0000000140A355C0
void Owner_140A355C0::Enqueue(void* pHandle, bool bFirst, bool bSecond)
{
    Request_140A355C0 tRequest = MakeRequest(pHandle, 1, bFirst, bSecond);
    sub_0000000140A60560(&tQueue, &tRequest);
}
