// Queues a request keyed by a handle with the given kind, flags and index.
struct Key_1409BDE50
{
    void* pHandle;
    unsigned long long nVersion;
};

struct Options_1409BDE50
{
    unsigned char bKind;
    bool bFirst;
    bool bSecond;
    int nIndex;
};

struct OverrideRecord_1409ED820
{
    Key_1409BDE50 tKey;
    Options_1409BDE50 tOptions;
};

inline OverrideRecord_1409ED820 MakeRequest(void* pHandle, unsigned char bKind, bool bFirst, bool bSecond, int nIndex)
{
    OverrideRecord_1409ED820 tRequest;
    tRequest.tKey.pHandle = pHandle;
    tRequest.tKey.nVersion = 0;
    tRequest.tOptions.bKind = bKind;
    tRequest.tOptions.bFirst = bFirst;
    tRequest.tOptions.bSecond = bSecond;
    tRequest.tOptions.nIndex = nIndex;
    return tRequest;
}

class Queue_1409BDE50
{
public:
    char aPad0[0x18];
};

void sub_00000001409ED820(Queue_1409BDE50* pVector, const OverrideRecord_1409ED820* pChange);   // 0x00000001409ED820

class Owner_1409BDF50
{
public:
    void Enqueue(void* pHandle, bool bFirst, bool bSecond, int nIndex);

    char aPad0[0x18];
    Queue_1409BDE50 tQueue;
};

// 0x00000001409BDF50
void Owner_1409BDF50::Enqueue(void* pHandle, bool bFirst, bool bSecond, int nIndex)
{
    OverrideRecord_1409ED820 tRequest = MakeRequest(pHandle, 5, bFirst, bSecond, nIndex);
    sub_00000001409ED820(&tQueue, &tRequest);
}
