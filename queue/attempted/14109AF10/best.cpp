struct Target_1410743A0;

struct Channel_1410743A0
{
    virtual Target_1410743A0* GetTarget();
};

struct Reply_1411B60C0;
struct Service_1411B60C0
{
    virtual void Slot0(); virtual void Slot1();
    virtual Channel_1410743A0* GetChannel(int nChannel);              // slot 2
    virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_1411B60C0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_1411B60C0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

struct Key_1410743A0
{
    unsigned long long nValue;
};
void sub_00000001410C95E0(Target_1410743A0* pTarget, const Key_1410743A0* pKey);   // 0x00000001410C95E0

inline void Remove_14109AF10(int nChannel, unsigned long long nId)
{
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
        {
            Key_1410743A0 tKey = { nId };
            sub_00000001410C95E0(pTarget, &tKey);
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// blz::function: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object lives in the slot.
struct Function_14109AF10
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
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    __forceinline ~Function_14109AF10() { Reset(); }
};

struct CallbackNode_14109AF10
{
    CallbackNode_14109AF10* pNext;          // 0x00
    unsigned long long nKey;                // 0x08
    Function_14109AF10 tCallback;           // 0x10
};

template <class Node>
struct Map_14109AF10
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
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Guard_14109AF10
{
    CRITICAL_SECTION& tSection;

    __forceinline Guard_14109AF10(CRITICAL_SECTION& t) : tSection(t) { EnterCriticalSection(&tSection); }
    __forceinline ~Guard_14109AF10() { LeaveCriticalSection(&tSection); }
};

struct Owner_14109AF10
{
    char aUnknown00[0x30];
    Map_14109AF10<CallbackNode_14109AF10> tCallbacks;   // 0x30
    char aUnknown48[0x50 - 0x48];
    CRITICAL_SECTION tLock;                 // 0x50

    void sub_000000014109AF10(int nChannel);
};

// Takes back the notification callback from the channel with this id and drops every callback kept here.
// 0x000000014109AF10
void Owner_14109AF10::sub_000000014109AF10(int nChannel)
{
    Remove_14109AF10(nChannel, 0x2362BECDC0000001ull);
    Guard_14109AF10 tGuard(tLock);
    tCallbacks.Clear();
}
