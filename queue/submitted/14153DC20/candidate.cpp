// Tells what kind of device has this id: 0 when its slot is not in use, 2 for the devices the check knows, else 1.
// Returns 0 or a 0x8092xxxx error.
long sub_0000000141545AA0();   // 0x0000000141545AA0
void sub_0000000141545AD0();   // 0x0000000141545AD0
long sub_000000014153EDF0(int nId);   // 0x000000014153EDF0

struct Slot_14153F350;
int sub_000000014153F350(int nId, Slot_14153F350** ppSlot, bool bUsedOnly);   // 0x000000014153F350

extern bool g_0000000141D4ADF2;   // 0x0000000141D4ADF2

bool sub_000000014153FB30(unsigned short vendorId, unsigned short productId);   // 0x000000014153FB30
struct DeviceSlot_14153DC20
{
    unsigned char bUsed;                    // 0x000
    unsigned char n001;                     // 0x001
    unsigned short nVendorId;               // 0x002
    unsigned short nProductId;              // 0x004
};

// 0x000000014153DC20
int sub_000000014153DC20(int nId, int* pKind)
{
    if (!(*(char*)&g_0000000141D4ADF2))
        return 0x80920005;
    if (!pKind)
        return 0x80920001;
    if (sub_0000000141545AA0())
        return 0x809200FF;
    if (sub_000000014153EDF0(nId) < 0)
    {
        sub_0000000141545AD0();
        return 0x80920003;
    }
    DeviceSlot_14153DC20* pSlot;
    int nResult = sub_000000014153F350(nId, reinterpret_cast<Slot_14153F350**>(&pSlot), false);
    if (nResult == 0)
    {
        if (pSlot->bUsed)
            *pKind = sub_000000014153FB30(pSlot->nVendorId, pSlot->nProductId) ? 2 : 1;
        else
            *pKind = 0;
    }
    else
        nResult = 0x80920003;
    sub_0000000141545AD0();
    return nResult;
}
