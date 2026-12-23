struct SharedPtr_140097000;
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
void sub_000000014094EC60(void* pOwned);   // 0x000000014094EC60
// iblis: differs called here with the owned object in rcx; the other unit only forwards to it with no arguments
void sub_000000014094F860(void* pOwned);   // 0x000000014094F860
// iblis: differs called here with the owned object in rcx, as the units that release such members do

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

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1409C9340
{
    unsigned long long nValue;              // 0x00

    IPayload_1409C9340* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_1409C9340*)(nValue & ~1ull) : (IPayload_1409C9340*)this;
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
};

// An owning pointer released with Release.
template <void (*Release)(void*)>
struct Owned_1409C9340
{
    void* pObject;

    __forceinline Owned_1409C9340& operator=(Owned_1409C9340&& tOther)
    {
        if (pObject)
            Release(pObject);
        pObject = tOther.pObject;
        tOther.pObject = nullptr;
        return *this;
    }
};

struct Member_1409C9340
{
    long long a[2];
    Member_1409C9340& operator=(Member_1409C9340& tRight)
    {
        sub_0000000140097000(reinterpret_cast<SharedPtr_140097000*>(this), reinterpret_cast<SharedPtr_140097000*>(&tRight));
        return *this;
    }
};

struct Record_1409C9340
{
    Owned_1409C9340<sub_000000014094EC60> tFirst;    // 0x00
    Member_1409C9340 tMember;                         // 0x08
    Owned_1409C9340<sub_000000014094F860> tSecond;   // 0x18
    int n20;                                          // 0x20
    int n24;                                          // 0x24
    int n28;                                          // 0x28
    Function_1409C9340 tCallback;                     // 0x30
};

// The record's move assignment.
// 0x00000001409C9340
Record_1409C9340* sub_00000001409C9340(Record_1409C9340* pThis, Record_1409C9340* pOther)
{
    pThis->tFirst = static_cast<Owned_1409C9340<sub_000000014094EC60>&&>(pOther->tFirst);
    pThis->tMember = pOther->tMember;
    pThis->tSecond = static_cast<Owned_1409C9340<sub_000000014094F860>&&>(pOther->tSecond);
    pThis->n20 = pOther->n20;
    pThis->n24 = pOther->n24;
    pThis->n28 = pOther->n28;
    pThis->tCallback = static_cast<Function_1409C9340&&>(pOther->tCallback);
    return pThis;
}
