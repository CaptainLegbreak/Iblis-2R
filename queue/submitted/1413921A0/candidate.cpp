#include <intrin.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    sub_0000000140069E80_Object* Get()
    {
        return bHeap ? (sub_0000000140069E80_Object*)(nValue & ~1ull) : (sub_0000000140069E80_Object*)this;
    }
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct RefCount_1401B1C30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_1400872C0
{
    void* pObject;                  // 0x00
    RefCount_1401B1C30* pRep;       // 0x08

    ~SharedPtr_1400872C0()
    {
        RefCount_1401B1C30* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};

// A callback in a small-buffer slot together with the target it was bound to.
struct Binding_1413921A0
{
    Tagged14005F1C0 tCallback;              // 0x00 (small-buffer slot)
    char a08[0x20];
    SharedPtr_1400872C0 tTarget;            // 0x28

    // Drops the target (cleared first when set), then destroys the held callback.
    void Destroy()
    {
        if (tTarget.pObject)
        {
            SharedPtr_1400872C0 tOld;
            tOld.pRep = tTarget.pRep;
            tTarget.pObject = nullptr;
            tTarget.pRep = nullptr;
        }
        tTarget.~SharedPtr_1400872C0();
        if (sub_0000000140069E80_Object* pHeld = tCallback.Get())
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tCallback);
        }
    }
};

struct Object_1413921A0
{
    char a00[0x10];
    Binding_1413921A0 tBinding;             // 0x10
};

// 0x00000001413921A0
void sub_00000001413921A0(Object_1413921A0* pThis)
{
    pThis->tBinding.Destroy();
}
