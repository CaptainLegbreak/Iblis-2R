// Queues a request keyed by a handle with the given options.
struct Key_140A35670
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_140A35670
{
    unsigned char bKind;
    bool bFirst;
    bool bSecond;
    int nIndex;
};

struct Request_140A35670
{
    Key_140A35670 tKey;
    Options_140A35670 tOptions;
};

inline Request_140A35670 MakeRequest(void* pHandle, unsigned char bKind, bool bFirst, bool bSecond)
{
    Request_140A35670 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = 0;
    tRequest.tOptions.bKind = bKind;
    tRequest.tOptions.bFirst = bFirst;
    tRequest.tOptions.bSecond = bSecond;
    tRequest.tOptions.nIndex = -1;
    return tRequest;
}

class Queue_140A35670
{
public:
    char aPad0[0x38];
};

void sub_0000000140A60560(Queue_140A35670* pQueue, const Request_140A35670* pRequest);   // 0x0000000140A60560
// iblis: differs the queue is typed through its own owner here

class Owner_140A35670
{
public:
    void Enqueue(void* pHandle, bool bFirst, bool bSecond);

    char aPad0[0x38];
    Queue_140A35670 tQueue;
};

// 0x0000000140A35670
void Owner_140A35670::Enqueue(void* pHandle, bool bFirst, bool bSecond)
{
    Request_140A35670 tRequest = MakeRequest(pHandle, 2, bFirst, bSecond);
    sub_0000000140A60560(&tQueue, &tRequest);
}
