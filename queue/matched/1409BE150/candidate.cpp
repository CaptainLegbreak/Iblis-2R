// Queues a request keyed by a handle with fixed options.
struct Key_1409BE150
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_1409BE150
{
    unsigned char nKind;
    unsigned char nFirst;
    unsigned char nSecond;
    int nIndex;
};

struct Request_1409BE150
{
    Key_1409BE150 tKey;
    Options_1409BE150 tOptions;
};

inline Request_1409BE150 MakeRequest(void* pHandle, unsigned long long nVersion, unsigned char nKind, unsigned char nFirst, unsigned char nSecond)
{
    Request_1409BE150 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = nVersion;
    tRequest.tOptions.nKind = nKind;
    tRequest.tOptions.nFirst = nFirst;
    tRequest.tOptions.nSecond = nSecond;
    tRequest.tOptions.nIndex = -1;
    return tRequest;
}

class Queue_1409BDE50
{
public:
    char aPad0[0x18];
};

struct OverrideRecord_1409ED820;
void sub_00000001409ED820(Queue_1409BDE50* pQueue, const OverrideRecord_1409ED820* pRequest);   // 0x00000001409ED820

class Owner_1409BE150
{
public:
    void Enqueue(void* pHandle, unsigned long long nVersion);

    char aPad0[0x18];
    Queue_1409BDE50 tQueue;
};

// 0x00000001409BE150
void Owner_1409BE150::Enqueue(void* pHandle, unsigned long long nVersion)
{
    Request_1409BE150 tRequest = MakeRequest(pHandle, nVersion, 11, 0x80, 0x80);
    sub_00000001409ED820(&tQueue, reinterpret_cast<const OverrideRecord_1409ED820*>(&tRequest));
}
