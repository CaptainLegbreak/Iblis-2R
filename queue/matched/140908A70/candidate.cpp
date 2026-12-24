// 0x0000000140908A70  copies a range of {int, int, callback} entries into uninitialized storage, returns the end of the destination
#include <new>

struct Storage_14006E5A0
{
    unsigned long long aWords[5];
};
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

// A type-erased callback: 0x28 bytes of storage, copied by 0x14006E5A0.
struct Callback_140908A70
{
    unsigned long long aWords[5];

    Callback_140908A70(const Callback_140908A70& tSource)
    {
        aWords[0] = 1;
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<Callback_140908A70*>(&tSource)));
    }
};

struct Value_140908A70
{
    int nB;                                          // +0x00
    Callback_140908A70 tCallback;                    // +0x08
};

struct Entry_140908A70
{
    int nA;                                          // +0x00
    Value_140908A70 tValue;                          // +0x08
};

// 0x0000000140908A70
Entry_140908A70* sub_0000000140908A70(const Entry_140908A70* pFirst, const Entry_140908A70* pLast, Entry_140908A70* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        ::new (static_cast<void*>(pDest)) Entry_140908A70(*pFirst);
    return pDest;
}
