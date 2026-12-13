struct Key_140A356C0
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_140A356C0
{
    unsigned char nKind;
    bool bFirst;
    bool bSecond;
    int nIndex;
};

struct Request_140A356C0
{
    Key_140A356C0 tKey;
    Options_140A356C0 tOptions;
};

inline Request_140A356C0 MakeRequest(void* pHandle, unsigned char nKind, bool bFirst, bool bSecond, int nIndex)
{
    Request_140A356C0 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = 0;
    tRequest.tOptions.nKind = nKind;
    tRequest.tOptions.bFirst = bFirst;
    tRequest.tOptions.bSecond = bSecond;
    tRequest.tOptions.nIndex = nIndex;
    return tRequest;
}

class Queue_140A356C0
{
public:
    char aPad0[0x18];
};

void sub_0000000140A60560(Queue_140A356C0* pQueue, const Request_140A356C0* pRequest);   // 0x0000000140A60560
// iblis: differs the request layout for this request kind

class Owner_140A356C0
{
public:
    void Enqueue(void* pHandle, bool bFirst, bool bSecond, int nIndex);

    char aPad0[0x38];
    Queue_140A356C0 tQueue;   // 0x38
};

// Queues a kind-6 request for the handle.
// 0x0000000140A356C0
void Owner_140A356C0::Enqueue(void* pHandle, bool bFirst, bool bSecond, int nIndex)
{
    Request_140A356C0 tRequest = MakeRequest(pHandle, 6, bFirst, bSecond, nIndex);
    sub_0000000140A60560(&tQueue, &tRequest);
}
