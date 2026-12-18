// Game.cpp (Terror Zones): the int at +0x30 of the client's terror-zone table (a blz::unique_ptr global, asserted
// non-null by its operator->).
#include "D2Assert.h"

struct D2TerrorZoneTableStrc
{
    char _unk0x00[0x30];
    int n30;                                         // +0x30
};

template <typename T>
struct TerrorZoneUniquePtr
{
    T* pObject;

    T* operator->() const
    {
#line 226 "package_cache\\blz\\3.11.4\\include\\blz\\mem_unique_ptr.h"
        D2_ASSERT(pObject != nullptr);
        return pObject;
    }
};

extern TerrorZoneUniquePtr<D2TerrorZoneTableStrc> g_0000000142A236E0;   // 0x0000000142A236E0

// 0x000000014008AE30
int sub_000000014008AE30()
{
    return g_0000000142A236E0->n30;
}
