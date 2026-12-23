// Tears an object down: its 20 equal members 0x98 bytes apart, then the last one at 0xBE8, and returns the object.
#include <new>

struct Holder_14051EEA0;
Holder_14051EEA0* sub_000000014051EEA0(Holder_14051EEA0* pMember);   // 0x000000014051EEA0
struct Settings_14051EF20
{
    Settings_14051EF20();   // 0x000000014051EF20
};

// 0x000000014085DD00
void* sub_000000014085DD00(char* pThis)
{
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x98));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x130));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x1C8));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x260));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x2F8));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x390));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x428));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x4C0));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x558));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x5F0));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x688));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x720));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x7B8));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x850));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x8E8));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0x980));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0xA18));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0xAB0));
    sub_000000014051EEA0((Holder_14051EEA0*)(pThis + 0xB48));
    *reinterpret_cast<void**>(pThis + 0xBE0) = nullptr;
    new (pThis + 0xBE8) Settings_14051EF20();
    return pThis;
}
