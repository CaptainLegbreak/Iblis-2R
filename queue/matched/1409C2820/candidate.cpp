// Queues a request keyed by a handle with the given options.
struct Key_1409C2820
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_1409C2820
{
    bool bKind;
    bool bFirst;
    bool bSecond;
    int nIndex;
};

struct Request_1409C2820
{
    Key_1409C2820 tKey;
    Options_1409C2820 tOptions;
};

inline Request_1409C2820 MakeRequest(void* pHandle, bool bKind, bool bFirst, bool bSecond)
{
    Request_1409C2820 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = 0;
    tRequest.tOptions.bKind = bKind;
    tRequest.tOptions.bFirst = bFirst;
    tRequest.tOptions.bSecond = bSecond;
    tRequest.tOptions.nIndex = -1;
    return tRequest;
}

class Queue_1409C2820
{
public:
    char aPad0[0x18];
};

void sub_00000001409ED820(Queue_1409C2820* pQueue, const Request_1409C2820* pRequest);   // 0x00000001409ED820
// iblis: differs the queue is typed through its own owner here

class Owner_1409C2820
{
public:
    void Enqueue(void* pHandle, bool bFirst, bool bSecond);

    char aPad0[0x38];
    Queue_1409C2820 tQueue;
};

// 0x00000001409C2820
void Owner_1409C2820::Enqueue(void* pHandle, bool bFirst, bool bSecond)
{
    Request_1409C2820 tRequest = MakeRequest(pHandle, 0, bFirst, bSecond);
    sub_00000001409ED820(&tQueue, &tRequest);
}
