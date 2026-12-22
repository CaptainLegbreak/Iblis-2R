// 0x000000014097B4B0  copies a range of {int, int, callback} entries into uninitialized storage, returns the end of the destination
#include <new>

struct Storage_1400781C0
{
    unsigned long long aWords[5];
};
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

// A type-erased callback: 0x28 bytes of storage, copied by 0x1400781C0.
struct Callback_14097B4B0
{
    unsigned long long aWords[5];

    Callback_14097B4B0(const Callback_14097B4B0& tSource)
    {
        aWords[0] = 1;
        sub_00000001400781C0(reinterpret_cast<Storage_1400781C0*>(this), reinterpret_cast<Storage_1400781C0*>(const_cast<Callback_14097B4B0*>(&tSource)));
    }
};

struct Value_14097B4B0
{
    int nB;                                          // +0x00
    Callback_14097B4B0 tCallback;                    // +0x08
};

struct Entry_14097B4B0
{
    int nA;                                          // +0x00
    Value_14097B4B0 tValue;                          // +0x08
};

// 0x000000014097B4B0
Entry_14097B4B0* sub_000000014097B4B0(const Entry_14097B4B0* pFirst, const Entry_14097B4B0* pLast, Entry_14097B4B0* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ::new (static_cast<void*>(pDest)) Entry_14097B4B0(*pFirst);
    return pDest;
}
