extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct Callable_140938A30
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Callable_140938A30* Get()
    {
        return bHeap ? (Callable_140938A30*)(nValue & ~1ull) : (Callable_140938A30*)this;
    }
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged); // 0x000000014005EF70

struct Item_140938A30
{
    char pad00[8];
    char aBody[0x228]; // 0x08
};

extern char g_0000000141C1C460[];                       // 0x0000000141C1C460
void sub_00000001409383E0(void* pBody, void* pContext); // 0x00000001409383E0
struct Member_140932400;
void sub_0000000140932400(Member_140932400* pBody);   // 0x0000000140932400

struct Items_140938A30
{
    Item_140938A30* pData;    // 0x00
    unsigned long long nSize; // 0x08
    Item_140938A30* begin()
    {
        return pData;
    }
    Item_140938A30* end()
    {
        return pData + nSize;
    }
    void Clear()
    {
        for (Item_140938A30& tItem : *this)
            sub_00000001409383E0(tItem.aBody, g_0000000141C1C460);
        for (Item_140938A30& tItem : *this)
            sub_0000000140932400((Member_140932400*)tItem.aBody);
        nSize = 0;
    }
};

struct Owner_140938A30
{
    Items_140938A30 tItems; // 0x00
    char pad10[0x1B08 - 0x10];
    char volatile bPending; // 0x1B08
    char pad1B09[7];
    Tagged14005F1C0 tOnClear; // 0x1B10
};

// Clears the pending flag and runs the clear callback (then drops it), then passes every item to 1409383E0 with the
// shared context, destroys each and empties the list.
// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x0000000140938A30
void sub_0000000140938A30(Owner_140938A30* pThis, long long u1_)
{
    _InterlockedExchange8(&pThis->bPending, 0);
    Tagged14005F1C0* pCallback = &pThis->tOnClear;
    if (pCallback->Get())
    {
        pCallback->Get()->Invoke();
        if (Callable_140938A30* pHeld = pCallback->Get())
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(pCallback);
        }
    }
    pThis->tItems.Clear();
}
