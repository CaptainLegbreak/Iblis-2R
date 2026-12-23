struct Target_1410F8740;

struct Channel_1410F8740
{
    virtual Target_1410F8740* GetTarget();
};

struct Reply_14123A930;
struct Service_14123A930
{
    virtual void Slot0(); virtual void Slot1();
    virtual Channel_1410F8740* GetChannel(int nChannel);              // slot 2
    virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_14123A930* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_14123A930* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct Key_1410F8740
{
    unsigned long long nValue;
};
void sub_000000014114DC20(Target_1410F8740* pTarget, const Key_1410F8740* pKey);   // 0x000000014114DC20

inline void Remove_14111F640(int nChannel, unsigned long long nId)
{
    if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
    {
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
        {
            Key_1410F8740 tKey = { nId };
            sub_000000014114DC20(pTarget, &tKey);
        }
    }
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
struct FunctionImplBase
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// blz::function: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object lives in the slot.
struct Function_14111F640
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    FunctionImplBase* Get() { return (*(const unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this; }
    __forceinline void Reset()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    __forceinline ~Function_14111F640() { Reset(); }
};

struct CallbackNode_14111F640
{
    CallbackNode_14111F640* pNext;          // 0x00
    unsigned long long nKey;                // 0x08
    Function_14111F640 tCallback;           // 0x10
};

template <class Node>
struct Map_14111F640
{
    unsigned long long nBucketCount;        // 0x00
    Node** ppBuckets;                       // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node* pNext = pNode->pNext;
                    pNode->~Node();
                    sub_0000000140BB4BD0()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Guard_14111F640
{
    CRITICAL_SECTION& tSection;

    __forceinline Guard_14111F640(CRITICAL_SECTION& t) : tSection(t) { EnterCriticalSection(&tSection); }
    __forceinline ~Guard_14111F640() { LeaveCriticalSection(&tSection); }
};

struct Owner_14111F640
{
    char aUnknown00[0x30];
    Map_14111F640<CallbackNode_14111F640> tCallbacks;   // 0x30
    char aUnknown48[0x50 - 0x48];
    CRITICAL_SECTION tLock;                 // 0x50

    void sub_000000014111F640(int nChannel);
};

// Takes back the notification callback from the channel with this id and drops every callback kept here.
// 0x000000014111F640
void Owner_14111F640::sub_000000014111F640(int nChannel)
{
    Remove_14111F640(nChannel, 0x2362BECDC0000001ull);
    Guard_14111F640 tGuard(tLock);
    tCallbacks.Clear();
}
