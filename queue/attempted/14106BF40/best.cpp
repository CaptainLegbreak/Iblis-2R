#include <iso646.h>
struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) int SleepConditionVariableSRW(_RTL_CONDITION_VARIABLE*, _RTL_SRWLOCK*, unsigned long, unsigned long);
extern "C" __declspec(dllimport) void WakeAllConditionVariable(_RTL_CONDITION_VARIABLE*);

struct Key_14106FCA0;
struct Node_14106FCA0;
struct Iterator_14106FCA0
{
    Node_14106FCA0* pNode;                  // 0x00
    Node_14106FCA0** pBucket;               // 0x08
    Node_14106FCA0** pEnd;                  // 0x10
};
struct Map_14106FCA0
{
    unsigned long long nBuckets;            // 0x00
    Node_14106FCA0** pBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_14106FCA0 Find(const Key_14106FCA0& tKey) const;   // 0x000000014106FCA0
};
struct Map_14106D480;
struct Message_0000000141141380;
void sub_000000014106D480(Map_14106D480* pMap, const Message_0000000141141380& tId);   // 0x000000014106D480

// What is kept for an id: the id again and whether it has been confirmed.
struct Value_14106BF40
{
    char aId[0x30];                         // 0x00
    bool bConfirmed;                        // 0x30
};
struct Node_14106FCA0
{
    Node_14106FCA0* pNext;                  // 0x00
    char aKey[0x28];                        // 0x08
    Value_14106BF40 tValue;                 // 0x30
};

// A lock for many readers or one writer.
struct SharedMutex_14106BF40
{
    _RTL_SRWLOCK tLock;                     // 0x00
    _RTL_CONDITION_VARIABLE tWriterGone;    // 0x08
    _RTL_CONDITION_VARIABLE tReadersGone;   // 0x10
    unsigned int nState;                    // 0x18, bit 31: a writer; the rest: the readers

    __forceinline void Lock()
    {
        AcquireSRWLockExclusive(&tLock);
        while ((int)nState < 0)
            SleepConditionVariableSRW(&tWriterGone, &tLock, ~0UL, 0);
        nState |= 0x80000000;
        while (nState & 0x7FFFFFFF)
            SleepConditionVariableSRW(&tReadersGone, &tLock, ~0UL, 0);
        ReleaseSRWLockExclusive(&tLock);
    }
    __forceinline void Unlock()
    {
        AcquireSRWLockExclusive(&tLock);
        nState = 0;
        WakeAllConditionVariable(&tWriterGone);
        ReleaseSRWLockExclusive(&tLock);
    }
};
struct WriteGuard_14106BF40
{
    SharedMutex_14106BF40& t;
    __forceinline WriteGuard_14106BF40(SharedMutex_14106BF40& tMutex) : t(tMutex) { t.Lock(); }
    __forceinline ~WriteGuard_14106BF40() { t.Unlock(); }
};

struct CallbackImpl_14106BF40
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const int& nCode);  // 0x08
};
struct Bits_14106BF40 { unsigned char bHeap : 1; };
// blz::function: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object lives in the slot.
struct Callback_14106BF40
{
    unsigned long long nValue;              // 0x00

    CallbackImpl_14106BF40* Get() const { return IsHeap() ? (CallbackImpl_14106BF40*)(nValue & ~1ull) : (CallbackImpl_14106BF40*)this; }
    bool IsHeap() const { return ((const Bits_14106BF40*)&nValue)->bHeap; }
    unsigned long long Pointer() const { return nValue & ~1ull; }
    bool IsEmpty() const
    {
        if (!IsHeap())
            return false;
        return (nValue & ~1ull) == 0;
    }
    __forceinline void operator()(const int& nCode) const
    {
        if (IsEmpty())
            return;
        int nArg = nCode;
        Get()->Invoke(nArg);
    }
};

struct Reply_14106BF40
{
    char unk00[0x20];
    const Key_14106FCA0** ppIds;            // 0x20
    int nIds;                               // 0x28

    const Key_14106FCA0** begin() const { return ppIds; }
    const Key_14106FCA0** end() const { return ppIds + nIds; }
};

struct Object_14106BF40
{
    char unk00[0x28];
    Map_14106FCA0 tMap;                     // 0x28
    char unk40[8];
    SharedMutex_14106BF40 tMutex;           // 0x48

    Value_14106BF40* Find(const Key_14106FCA0& tKey)
    {
        const Iterator_14106FCA0 it = tMap.Find(tKey);
        if (it.pNode)
            return &it.pNode->tValue;
        return nullptr;
    }
    void OnReply(const int* pStatus, const Reply_14106BF40* pReply, const Callback_14106BF40* pCallback);
};

// Takes the server's answer for a list of ids: forgets each one on an error, else notes it as confirmed, and reports
// the outcome; an id that is not known ends it with code 4.
// 0x000000014106BF40
void Object_14106BF40::OnReply(const int* pStatus, const Reply_14106BF40* pReply, const Callback_14106BF40* pCallback)
{
    WriteGuard_14106BF40 tGuard(tMutex);
    for (const Key_14106FCA0* const pId : *pReply)
    {
        Value_14106BF40* const pValue = Find(*pId);
        if (!pValue)
        {
            (*pCallback)(4);
            return;
        }
        if (*pStatus)
            sub_000000014106D480((Map_14106D480*)this, *(const Message_0000000141141380*)pValue);
        else
            pValue->bConfirmed = true;
    }
    (*pCallback)(*pStatus);
}
