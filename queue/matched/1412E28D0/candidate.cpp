struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
inline void FreeMemory_1412E28D0(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct ControlBlock_1412E28D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void DestroyObject();
    virtual void DestroySelf();

    volatile long nStrong;                  // 0x08
    volatile long nWeak;                    // 0x0C
};
struct SharedPtr_1412E28D0
{
    void* pObject;                          // 0x00
    ControlBlock_1412E28D0* pControl;       // 0x08

    ~SharedPtr_1412E28D0()
    {
        ControlBlock_1412E28D0* const p = pControl;
        if (p && _InterlockedExchangeAdd(&p->nStrong, -1) == 1)
        {
            p->DestroyObject();
            if (_InterlockedExchangeAdd(&p->nWeak, -1) == 1)
                p->DestroySelf();
        }
    }
};
struct Id_1412E28D0
{
    unsigned long long nId;
};
struct Shared_1412E28D0
{
    unsigned long long nId;                 // 0x00
    SharedPtr_1412E28D0 tObject;            // 0x08
};
template <class T> struct Node_1412E28D0
{
    Node_1412E28D0* pNext;                  // 0x00
    T tValue;                               // 0x08
};
template <class T> struct Map_1412E28D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1412E28D0<T>** ppBuckets;          // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_1412E28D0<T>* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_1412E28D0<T>* pNext = pNode->pNext;
                    pNode->tValue.~T();
                    FreeMemory_1412E28D0(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};

struct Object_1412E28D0
{
    char unk0x00[0x50];
    bool b50;                               // 0x50
    char unk0x51[0xF];
    unsigned long long q60;                 // 0x60
    unsigned long long q68;                 // 0x68
    Map_1412E28D0<Shared_1412E28D0> tShared;    // 0x70
    Map_1412E28D0<Id_1412E28D0> tIds;       // 0x90
};

// Switches the object off and empties its two hash maps, keeping their bucket arrays.
// 0x00000001412E28D0
void sub_00000001412E28D0(Object_1412E28D0* pThis)
{
    pThis->b50 = false;
    pThis->tIds.Clear();
    pThis->q60 = 0;
    pThis->tShared.Clear();
}
