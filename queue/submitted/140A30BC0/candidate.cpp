// Queues a request keyed by a handle with the given options.
struct Key_140A30BC0
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_140A30BC0
{
    unsigned char bKind;
    bool bFirst;
    bool bSecond;
    int nIndex;
};

struct Request_140A30BC0
{
    Key_140A30BC0 tKey;
    Options_140A30BC0 tOptions;
};

inline Request_140A30BC0 MakeRequest(void* pHandle, unsigned char bKind, bool bFirst, bool bSecond)
{
    Request_140A30BC0 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = 0;
    tRequest.tOptions.bKind = bKind;
    tRequest.tOptions.bFirst = bFirst;
    tRequest.tOptions.bSecond = bSecond;
    tRequest.tOptions.nIndex = -1;
    return tRequest;
}

class Queue_140A30BC0
{
public:
    char aPad0[0x18];
};

void sub_0000000140A60560(Queue_140A30BC0* pQueue, const Request_140A30BC0* pRequest);   // 0x0000000140A60560
// iblis: differs the queue is typed through its own owner here

class Owner_140A30BC0
{
public:
    void Enqueue(void* pHandle, bool bFirst, bool bSecond);

    char aPad0[0x18];
    Queue_140A30BC0 tQueue;
};

// 0x0000000140A30BC0
void Owner_140A30BC0::Enqueue(void* pHandle, bool bFirst, bool bSecond)
{
    Request_140A30BC0 tRequest = MakeRequest(pHandle, 2, bFirst, bSecond);
    sub_0000000140A60560(&tQueue, &tRequest);
}
