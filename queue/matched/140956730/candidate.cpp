struct SharedPtr_1400869B0;
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
void sub_00000001408DD330(void* pOwned);   // 0x00000001408DD330
// iblis: differs called here with the owned object in rcx; the other unit only forwards to it with no arguments
void sub_00000001408DDF30(void* pOwned);   // 0x00000001408DDF30
// iblis: differs called here with the owned object in rcx, as the units that release such members do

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

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_140956730
{
    unsigned long long nValue;              // 0x00

    IPayload_140956730* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_140956730*)(nValue & ~1ull) : (IPayload_140956730*)this;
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
};

// An owning pointer released with Release.
template <void (*Release)(void*)>
struct Owned_140956730
{
    void* pObject;

    __forceinline Owned_140956730& operator=(Owned_140956730&& tOther)
    {
        if (pObject)
            Release(pObject);
        pObject = tOther.pObject;
        tOther.pObject = nullptr;
        return *this;
    }
};

struct Member_140956730
{
    long long a[2];
    Member_140956730& operator=(Member_140956730& tRight)
    {
        sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&tRight));
        return *this;
    }
};

struct Record_140956730
{
    Owned_140956730<sub_00000001408DD330> tFirst;    // 0x00
    Member_140956730 tMember;                         // 0x08
    Owned_140956730<sub_00000001408DDF30> tSecond;   // 0x18
    int n20;                                          // 0x20
    int n24;                                          // 0x24
    int n28;                                          // 0x28
    Function_140956730 tCallback;                     // 0x30
};

// The record's move assignment.
// 0x0000000140956730
Record_140956730* sub_0000000140956730(Record_140956730* pThis, Record_140956730* pOther)
{
    pThis->tFirst = static_cast<Owned_140956730<sub_00000001408DD330>&&>(pOther->tFirst);
    pThis->tMember = pOther->tMember;
    pThis->tSecond = static_cast<Owned_140956730<sub_00000001408DDF30>&&>(pOther->tSecond);
    pThis->n20 = pOther->n20;
    pThis->n24 = pOther->n24;
    pThis->n28 = pOther->n28;
    pThis->tCallback = static_cast<Function_140956730&&>(pOther->tCallback);
    return pThis;
}
