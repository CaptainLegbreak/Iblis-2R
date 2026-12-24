struct Target_1410743A0;
// Argument 3 is unused (LTCG drops its setup); what the caller passed there is not known.
void sub_00000001410C9270(Target_1410743A0* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x00000001410C9270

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

inline void Notify_1410679C0(int nChannel, unsigned long long nId)
{
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
            sub_00000001410C9270(pTarget, nId, pTarget, nullptr);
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
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

struct MessageBase1_1410679C0
{
    const void* pVtbl;                      // 0x00
    ~MessageBase1_1410679C0() { pVtbl = g_000000014167F0C8; }
};
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
struct Metadata1_1410679C0
{
    char aData[0x10];
    ~Metadata1_1410679C0() { sub_0000000140A02FE0(this); }
};
struct Message1_1410679C0 : MessageBase1_1410679C0
{
    Metadata1_1410679C0 tMetadata;             // 0x08
    char aUnknown18[0x20 - 0x18];
    ~Message1_1410679C0() { pVtbl = g_00000001416DE3E8; }
};

struct MessageBase2_1410679C0
{
    const void* pVtbl;                      // 0x00
    ~MessageBase2_1410679C0() { pVtbl = g_000000014167F0C8; }
};
extern void* g_00000001416DE220[];   // 0x00000001416DE220
struct Metadata2_1410679C0
{
    char aData[0x10];
    ~Metadata2_1410679C0() { sub_0000000140A02FE0(this); }
};
struct Message2_1410679C0 : MessageBase2_1410679C0
{
    Metadata2_1410679C0 tMetadata;             // 0x08
    char aUnknown18[0x28 - 0x18];
    ~Message2_1410679C0() { pVtbl = g_00000001416DE220; }
};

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
struct Function_1410679C0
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
    __forceinline ~Function_1410679C0() { Reset(); }
};

struct String_1410679C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[0x10];                     // 0x18

    ~String_1410679C0()
    {
        if (nCapacity >= 0)
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};

void sub_00000001410B0E00(void* pObject);   // 0x00000001410B0E00
struct Value_1410679C0
{
    char aData[8];
    ~Value_1410679C0() { sub_00000001410B0E00(this); }
};
struct FirstNode_1410679C0
{
    FirstNode_1410679C0* pNext;             // 0x00
    Message1_1410679C0 tKey;                // 0x08
    Value_1410679C0 tValue;                 // 0x28
};
struct SecondNode_1410679C0
{
    SecondNode_1410679C0* pNext;            // 0x00
    String_1410679C0 tName;                 // 0x08
    Message1_1410679C0 tKey;                // 0x30
    Message2_1410679C0 tValue;              // 0x50
};

template <class Node>
struct Map_1410679C0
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

struct Tables_1410679C0
{
    Map_1410679C0<FirstNode_1410679C0> tFirst;          // 0x00
    char aUnknown18[0x20 - 0x18];
    Map_1410679C0<SecondNode_1410679C0> tSecond;        // 0x20
};

struct Owner_1410679C0
{
    char aUnknown00[0x28];
    Tables_1410679C0* pTables;              // 0x28
    CRITICAL_SECTION tLock;                 // 0x30
    char aUnknown58[0xF8 - 0x58];
    Function_1410679C0 tOnFirst;            // 0xF8
    Function_1410679C0 tOnSecond;           // 0x120

    void sub_00000001410679C0(int nChannel);
};

// Takes back the two session callbacks from the channel with this id, empties both tables and drops the two callbacks.
// 0x00000001410679C0
void Owner_1410679C0::sub_00000001410679C0(int nChannel)
{
    Notify_1410679C0(nChannel, 0x7FE36B3280000001ull);
    Notify_1410679C0(nChannel, 0x7FE36B3280000002ull);
    {
        EnterCriticalSection(&tLock);
        Tables_1410679C0* pKept = pTables;
        pKept->tFirst.Clear();
        pKept->tSecond.Clear();
        LeaveCriticalSection(&tLock);
    }
    tOnFirst.Reset();
    tOnSecond.Reset();
}
