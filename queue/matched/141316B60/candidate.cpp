extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_141316B60
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    void DecrementWeak()
    {
        long nWeak = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nWeak - 1 == 0)
            DeleteThis();
    }
    void Decrement()
    {
        if (_InterlockedDecrement(&nUses) == 0)
        {
            Destroy();
            DecrementWeak();
        }
    }
};

struct Map_1413197C0;
void sub_00000001413197C0(Map_1413197C0* pMap);   // 0x00000001413197C0

struct SharedPtr_141316B60
{
    void* pObject;                  // 0x00
    RefCount_141316B60* pRefCount;  // 0x08
    ~SharedPtr_141316B60()
    {
        if (pRefCount)
            pRefCount->Decrement();
    }
};

struct Object_141316B60
{
    SharedPtr_141316B60 tFirst;     // 0x00
    SharedPtr_141316B60 tSecond;    // 0x10
    char aMap[1];                   // 0x20
};

// Destructor: clears the map at 0x20, then releases the two shared pointers in reverse order.
// 0x0000000141316B60
void sub_0000000141316B60(Object_141316B60* pThis)
{
    sub_00000001413197C0((Map_1413197C0*)pThis->aMap);
    pThis->tSecond.~SharedPtr_141316B60();
    pThis->tFirst.~SharedPtr_141316B60();
}
