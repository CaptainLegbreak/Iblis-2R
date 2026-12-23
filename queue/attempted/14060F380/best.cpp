#include <string.h>
// std::swap for an entry that holds a weak reference and five plain fields: move-constructs a temporary, then
// move-assigns both ways (each weak_ptr move-assignment drops the weak count it replaces).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14060F380
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    void DecrementWeak()
    {
        const long nCount = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nCount - 1 == 0)
            DeleteThis();
    }
};

template <class T> struct WeakPtr_14060F380
{
    T* pObject;
    RefCount_14060F380* pRep;

    WeakPtr_14060F380(WeakPtr_14060F380&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pRep = nullptr;
    }
    ~WeakPtr_14060F380()
    {
        if (pRep)
            pRep->DecrementWeak();
    }
    WeakPtr_14060F380& operator=(WeakPtr_14060F380&& tOther)
    {
        WeakPtr_14060F380(static_cast<WeakPtr_14060F380&&>(tOther)).Swap(*this);
        return *this;
    }
    void Swap(WeakPtr_14060F380& tOther)
    {
        T* pTempObject = pObject;
        pObject = tOther.pObject;
        tOther.pObject = pTempObject;
        RefCount_14060F380* pTempRep = pRep;
        pRep = tOther.pRep;
        tOther.pRep = pTempRep;
    }
};

struct Two { int a, b; };
struct Vector3
{
    float a[3];

    Vector3(const Vector3& t) { memcpy(a, t.a, sizeof(*this)); }
    Vector3& operator=(const Vector3& t) { memcpy(a, t.a, sizeof(*this)); return *this; }
};
struct Entry_14060F380
{
    WeakPtr_14060F380<void> tTarget;        // 0x00
    Two t10;                                // 0x10
    Two t18;                                // 0x18
    Vector3 t20;                            // 0x20
    bool b2C;                               // 0x2C

    Entry_14060F380(Entry_14060F380&&) = default;
    Entry_14060F380& operator=(Entry_14060F380&&) = default;
};

// 0x000000014060F380
void sub_000000014060F380(Entry_14060F380& tLeft, Entry_14060F380& tRight)
{
    Entry_14060F380 tTemp(static_cast<Entry_14060F380&&>(tLeft));
    tLeft = static_cast<Entry_14060F380&&>(tRight);
    tRight = static_cast<Entry_14060F380&&>(tTemp);
}
