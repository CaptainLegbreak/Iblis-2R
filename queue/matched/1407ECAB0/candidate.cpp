// Tears an object down: its 20 equal members 0x98 bytes apart, then the last one at 0xBE8, and returns the object.
#include <new>

struct Holder_1404B0B70;
Holder_1404B0B70* sub_00000001404B0B70(Holder_1404B0B70* pMember);   // 0x00000001404B0B70
struct Settings_1404B0BF0
{
    Settings_1404B0BF0();   // 0x00000001404B0BF0
};

// 0x00000001407ECAB0
void* sub_00000001407ECAB0(char* pThis)
{
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x98));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x130));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x1C8));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x260));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x2F8));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x390));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x428));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x4C0));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x558));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x5F0));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x688));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x720));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x7B8));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x850));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x8E8));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0x980));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0xA18));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0xAB0));
    sub_00000001404B0B70((Holder_1404B0B70*)(pThis + 0xB48));
    *reinterpret_cast<void**>(pThis + 0xBE0) = nullptr;
    new (pThis + 0xBE8) Settings_1404B0BF0();
    return pThis;
}
