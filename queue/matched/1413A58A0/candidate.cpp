extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_1413A58A0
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

struct Map_1413A8500;
void sub_00000001413A8500(Map_1413A8500* pMap);   // 0x00000001413A8500

struct SharedPtr_1413A58A0
{
    void* pObject;                  // 0x00
    RefCount_1413A58A0* pRefCount;  // 0x08
    ~SharedPtr_1413A58A0()
    {
        if (pRefCount)
            pRefCount->Decrement();
    }
};

struct Object_1413A58A0
{
    SharedPtr_1413A58A0 tFirst;     // 0x00
    SharedPtr_1413A58A0 tSecond;    // 0x10
    char aMap[1];                   // 0x20
};

// Destructor: clears the map at 0x20, then releases the two shared pointers in reverse order.
// 0x00000001413A58A0
void sub_00000001413A58A0(Object_1413A58A0* pThis)
{
    sub_00000001413A8500((Map_1413A8500*)pThis->aMap);
    pThis->tSecond.~SharedPtr_1413A58A0();
    pThis->tFirst.~SharedPtr_1413A58A0();
}
