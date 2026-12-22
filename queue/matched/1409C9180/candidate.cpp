// Swaps two records: moves the first into a temporary, move-assigns the second into the first, then moves the
// temporary into the second and destroys it.
#include <intrin.h>

struct SharedPtr_140097000;
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
struct Resource_14094EC60
{
    void Release();   // 0x000000014094EC60
};
struct Resource_14094F860
{
    void Release();   // 0x000000014094F860
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct IPayload_1409C9340
{
    virtual void Destroy(int nFlags);
};

struct Function_1409C9340
{
    unsigned long long nValue;              // 0x00
    unsigned char aStorage[0x28];           // 0x08  small callables live here

    IPayload_1409C9340* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_1409C9340*)(nValue & ~1ull) : (IPayload_1409C9340*)this;
    }
    __forceinline Function_1409C9340(Function_1409C9340&& tOther)
    {
        nValue = 1;
        sub_000000014008F8C0(&nValue, &tOther.nValue);
    }
    __forceinline Function_1409C9340& operator=(Function_1409C9340&& tOther)
    {
        if (IPayload_1409C9340* pObject = Get())
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
        sub_000000014008F8C0(&nValue, &tOther.nValue);
        return *this;
    }
    __forceinline ~Function_1409C9340()
    {
        if (IPayload_1409C9340* pObject = Get())
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

template <class R>
struct Owned_1409C9340
{
    void* pObject;

    __forceinline Owned_1409C9340(Owned_1409C9340&& tOther)
    {
        pObject = tOther.pObject;
        tOther.pObject = nullptr;
    }
    __forceinline Owned_1409C9340& operator=(Owned_1409C9340&& tOther)
    {
        if (pObject)
            ((R*)pObject)->Release();
        pObject = tOther.pObject;
        tOther.pObject = nullptr;
        return *this;
    }
    __forceinline ~Owned_1409C9340()
    {
        if (pObject)
            ((R*)pObject)->Release();
    }
};

struct RefCount_1409C9180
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

struct Member_1409C9340
{
    void* pObject;
    RefCount_1409C9180* pRefs;
    __forceinline Member_1409C9340(Member_1409C9340&& tOther)
    {
        pObject = tOther.pObject;
        pRefs = tOther.pRefs;
        tOther.pObject = nullptr;
        tOther.pRefs = nullptr;
    }
    Member_1409C9340& operator=(Member_1409C9340& tRight)
    {
        sub_0000000140097000(reinterpret_cast<SharedPtr_140097000*>(this), reinterpret_cast<SharedPtr_140097000*>(&tRight));
        return *this;
    }
    __forceinline ~Member_1409C9340()
    {
        if (pRefs)
            pRefs->Release();
    }
};

struct Record_1409C9340
{
    Owned_1409C9340<Resource_14094EC60> tFirst;    // 0x00
    Member_1409C9340 tMember;                         // 0x08
    Owned_1409C9340<Resource_14094F860> tSecond;   // 0x18
    int n20;                                          // 0x20
    float f24;                                        // 0x24
    int n28;                                          // 0x28
    Function_1409C9340 tCallback;                     // 0x30

    __forceinline Record_1409C9340(Record_1409C9340&& tOther)
        : tFirst(static_cast<Owned_1409C9340<Resource_14094EC60>&&>(tOther.tFirst)),
          tMember(static_cast<Member_1409C9340&&>(tOther.tMember)),
          tSecond(static_cast<Owned_1409C9340<Resource_14094F860>&&>(tOther.tSecond)),
          n20(tOther.n20), f24(tOther.f24), n28(tOther.n28),
          tCallback(static_cast<Function_1409C9340&&>(tOther.tCallback))
    {
    }
    __forceinline void MoveFrom(Record_1409C9340& tOther)
    {
        tFirst = static_cast<Owned_1409C9340<Resource_14094EC60>&&>(tOther.tFirst);
        tMember = tOther.tMember;
        tSecond = static_cast<Owned_1409C9340<Resource_14094F860>&&>(tOther.tSecond);
        n20 = tOther.n20;
        f24 = tOther.f24;
        n28 = tOther.n28;
        tCallback = static_cast<Function_1409C9340&&>(tOther.tCallback);
    }
};
Record_1409C9340* sub_00000001409C9340(Record_1409C9340* pThis, Record_1409C9340* pOther);   // 0x00000001409C9340

// 0x00000001409C9180
void sub_00000001409C9180(Record_1409C9340* pLeft, Record_1409C9340* pRight)
{
    Record_1409C9340 tTemp(static_cast<Record_1409C9340&&>(*pLeft));
    sub_00000001409C9340(pLeft, pRight);
    pRight->MoveFrom(tTemp);
}
