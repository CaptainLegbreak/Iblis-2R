extern "C" char _InterlockedExchange8(char volatile* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)

struct Callable_1409AB680
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Callable_1409AB680* Get()
    {
        return bHeap ? (Callable_1409AB680*)(nValue & ~1ull) : (Callable_1409AB680*)this;
    }
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged); // 0x000000014005F1C0

struct Item_1409AB680
{
    char pad00[8];
    char aBody[0x228]; // 0x08
};

extern char g_0000000141D0B630[];                       // 0x0000000141D0B630
void sub_00000001409AB030(void* pBody, void* pContext); // 0x00000001409AB030
struct Member_1409A5040;
void sub_00000001409A5040(Member_1409A5040* pBody);   // 0x00000001409A5040

struct Items_1409AB680
{
    Item_1409AB680* pData;    // 0x00
    unsigned long long nSize; // 0x08
    Item_1409AB680* begin()
    {
        return pData;
    }
    Item_1409AB680* end()
    {
        return pData + nSize;
    }
    void Clear()
    {
        for (Item_1409AB680& tItem : *this)
            sub_00000001409AB030(tItem.aBody, g_0000000141D0B630);
        for (Item_1409AB680& tItem : *this)
            sub_00000001409A5040((Member_1409A5040*)tItem.aBody);
        nSize = 0;
    }
};

struct Owner_1409AB680
{
    Items_1409AB680 tItems; // 0x00
    char pad10[0x1B08 - 0x10];
    char volatile bPending; // 0x1B08
    char pad1B09[7];
    Tagged14005F1C0 tOnClear; // 0x1B10
};

// Clears the pending flag and runs the clear callback (then drops it), then passes every item to 1409AB030 with the
// shared context, destroys each and empties the list.
// The parameters named u<n>_ are never read: they are inferred from the register choice alone.
// 0x00000001409AB680
void sub_00000001409AB680(Owner_1409AB680* pThis, long long u1_)
{
    _InterlockedExchange8(&pThis->bPending, 0);
    Tagged14005F1C0* pCallback = &pThis->tOnClear;
    if (pCallback->Get())
    {
        pCallback->Get()->Invoke();
        if (Callable_1409AB680* pHeld = pCallback->Get())
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(pCallback);
        }
    }
    pThis->tItems.Clear();
}
