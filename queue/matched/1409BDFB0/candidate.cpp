// Queues a request keyed by a handle with the given options.
struct Key_1409BDFB0
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_1409BDFB0
{
    unsigned char bKind;
    bool bFirst;
    bool bSecond;
    int nIndex;
};

struct Request_1409BDFB0
{
    Key_1409BDFB0 tKey;
    Options_1409BDFB0 tOptions;
};

inline Request_1409BDFB0 MakeRequest(void* pHandle, unsigned char bKind, bool bFirst, bool bSecond)
{
    Request_1409BDFB0 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = 0;
    tRequest.tOptions.bKind = bKind;
    tRequest.tOptions.bFirst = bFirst;
    tRequest.tOptions.bSecond = bSecond;
    tRequest.tOptions.nIndex = -1;
    return tRequest;
}

class Queue_1409BDFB0
{
public:
    char aPad0[0x18];
};

void sub_00000001409ED820(Queue_1409BDFB0* pQueue, const Request_1409BDFB0* pRequest);   // 0x00000001409ED820
// iblis: differs the queue is typed through its own owner here

class Owner_1409BDFB0
{
public:
    void Enqueue(void* pHandle, bool bFirst, bool bSecond);

    char aPad0[0x18];
    Queue_1409BDFB0 tQueue;
};

// 0x00000001409BDFB0
void Owner_1409BDFB0::Enqueue(void* pHandle, bool bFirst, bool bSecond)
{
    Request_1409BDFB0 tRequest = MakeRequest(pHandle, 2, bFirst, bSecond);
    sub_00000001409ED820(&tQueue, &tRequest);
}
