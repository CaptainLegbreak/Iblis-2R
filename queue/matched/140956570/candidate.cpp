// Swaps two records: moves the first into a temporary, move-assigns the second into the first, then moves the
// temporary into the second and destroys it.
#include <intrin.h>

struct SharedPtr_1400869B0;
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
struct Resource_1408DD330
{
    void Release();   // 0x00000001408DD330
};
struct Resource_1408DDF30
{
    void Release();   // 0x00000001408DDF30
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct IPayload_140956730
{
    virtual void Destroy(int nFlags);
};

struct Function_140956730
{
    unsigned long long nValue;              // 0x00
    unsigned char aStorage[0x28];           // 0x08  small callables live here

    IPayload_140956730* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_140956730*)(nValue & ~1ull) : (IPayload_140956730*)this;
    }
    __forceinline Function_140956730(Function_140956730&& tOther)
    {
        nValue = 1;
        sub_000000014007FF80(&nValue, &tOther.nValue);
    }
    __forceinline Function_140956730& operator=(Function_140956730&& tOther)
    {
        if (IPayload_140956730* pObject = Get())
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
        sub_000000014007FF80(&nValue, &tOther.nValue);
        return *this;
    }
    __forceinline ~Function_140956730()
    {
        if (IPayload_140956730* pObject = Get())
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

template <class R>
struct Owned_140956730
{
    void* pObject;

    __forceinline Owned_140956730(Owned_140956730&& tOther)
    {
        pObject = tOther.pObject;
        tOther.pObject = nullptr;
    }
    __forceinline Owned_140956730& operator=(Owned_140956730&& tOther)
    {
        if (pObject)
            ((R*)pObject)->Release();
        pObject = tOther.pObject;
        tOther.pObject = nullptr;
        return *this;
    }
    __forceinline ~Owned_140956730()
    {
        if (pObject)
            ((R*)pObject)->Release();
    }
};

struct RefCount_140956570
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            long nLeft = _InterlockedExchangeAdd(&nWeaks, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};

struct Member_140956730
{
    void* pObject;
    RefCount_140956570* pRefs;
    __forceinline Member_140956730(Member_140956730&& tOther)
    {
        pObject = tOther.pObject;
        pRefs = tOther.pRefs;
        tOther.pObject = nullptr;
        tOther.pRefs = nullptr;
    }
    Member_140956730& operator=(Member_140956730& tRight)
    {
        sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&tRight));
        return *this;
    }
    __forceinline ~Member_140956730()
    {
        if (pRefs)
            pRefs->Release();
    }
};

struct Record_140956730
{
    Owned_140956730<Resource_1408DD330> tFirst;    // 0x00
    Member_140956730 tMember;                         // 0x08
    Owned_140956730<Resource_1408DDF30> tSecond;   // 0x18
    int n20;                                          // 0x20
    float f24;                                        // 0x24
    int n28;                                          // 0x28
    Function_140956730 tCallback;                     // 0x30

    __forceinline Record_140956730(Record_140956730&& tOther)
        : tFirst(static_cast<Owned_140956730<Resource_1408DD330>&&>(tOther.tFirst)),
          tMember(static_cast<Member_140956730&&>(tOther.tMember)),
          tSecond(static_cast<Owned_140956730<Resource_1408DDF30>&&>(tOther.tSecond)),
          n20(tOther.n20), f24(tOther.f24), n28(tOther.n28),
          tCallback(static_cast<Function_140956730&&>(tOther.tCallback))
    {
    }
    __forceinline void MoveFrom(Record_140956730& tOther)
    {
        tFirst = static_cast<Owned_140956730<Resource_1408DD330>&&>(tOther.tFirst);
        tMember = tOther.tMember;
        tSecond = static_cast<Owned_140956730<Resource_1408DDF30>&&>(tOther.tSecond);
        n20 = tOther.n20;
        f24 = tOther.f24;
        n28 = tOther.n28;
        tCallback = static_cast<Function_140956730&&>(tOther.tCallback);
    }
};
Record_140956730* sub_0000000140956730(Record_140956730* pThis, Record_140956730* pOther);   // 0x0000000140956730

// 0x0000000140956570
void sub_0000000140956570(Record_140956730* pLeft, Record_140956730* pRight)
{
    Record_140956730 tTemp(static_cast<Record_140956730&&>(*pLeft));
    sub_0000000140956730(pLeft, pRight);
    pRight->MoveFrom(tTemp);
}
