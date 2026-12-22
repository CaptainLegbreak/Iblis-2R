#include <intrin.h>

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

// A shared pointer: the object and its reference count (moved by 0x140097000).
struct Member20_14057E040
{
    void* pObject;                          // 0x00
    RefCount_0000000140847080* pRefCount;   // 0x08

    Member20_14057E040(Member20_14057E040&& tOther) : pObject(tOther.pObject), pRefCount(tOther.pRefCount)
    {
        tOther.pObject = nullptr;
        tOther.pRefCount = nullptr;
    }
    __forceinline ~Member20_14057E040()
    {
        if (pRefCount)
        {
            if (_InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
            {
                RefCount_0000000140847080* pCount = pRefCount;
                pCount->Destroy();
                long nCount = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nCount - 1 == 0)
                    pRefCount->DeleteThis();
            }
        }
    }
};
Member20_14057E040* OwnedPair_14057DE10(Member20_14057E040* pThis, Member20_14057E040* pRight);   // 0x0000000140097000

// Drops one reference through a count already read (the element's destroy path).
__forceinline void Release_14057A630(RefCount_0000000140847080* pCount)
{
    if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        pCount->Destroy();
        if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
            pCount->DeleteThis();
    }
}

struct Owner_14057A630
{
    char pad00[0x38];
    Member20_14057E040* pBegin;             // 0x38
    Member20_14057E040* pEnd;               // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// Removes item nIndex by moving the last item into its place and dropping the last one.
// 0x000000014057A630
void Owner_14057A630::RemoveAt(unsigned long long nIndex)
{
    Member20_14057E040 tLast(static_cast<Member20_14057E040&&>(pEnd[-1]));
    OwnedPair_14057DE10(&pBegin[nIndex], &tLast);
    Release_14057A630(pEnd[-1].pRefCount);
    --pEnd;
}
