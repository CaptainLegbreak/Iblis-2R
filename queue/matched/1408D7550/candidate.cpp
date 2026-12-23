#include <new>

struct Owned_1408D77E0
{
    void* pObject;

    Owned_1408D77E0(Owned_1408D77E0&& tOther) : pObject(tOther.pObject) { tOther.pObject = nullptr; }
};

struct Head_1408D77E0
{
    int a[8];
};

struct Object_1408D77E0
{
    void* pUnknown00;                       // 0x00
    Head_1408D77E0 tHead;                   // 0x08
    Owned_1408D77E0 tOwned28;               // 0x28
    Owned_1408D77E0 tOwned30;               // 0x30
    Owned_1408D77E0 tOwned38;               // 0x38
    Owned_1408D77E0 tOwned40;               // 0x40
    Owned_1408D77E0 tOwned48;               // 0x48
    Owned_1408D77E0 tOwned50;               // 0x50
    Owned_1408D77E0 tOwned58;               // 0x58
    Owned_1408D77E0 tOwned60;               // 0x60

    Object_1408D77E0(Object_1408D77E0&& tOther) = default;
};

// Moves the objects in [pFirst, pLast) to raw memory at pDest. Returns the end of the new ones.
// 0x00000001408D7550
Object_1408D77E0* sub_00000001408D7550(Object_1408D77E0* pFirst, Object_1408D77E0* pLast, Object_1408D77E0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Object_1408D77E0((Object_1408D77E0&&)*pFirst);
    return pDest;
}
