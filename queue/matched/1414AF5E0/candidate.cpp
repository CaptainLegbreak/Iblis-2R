// Tells what kind of device has this id: 0 when its slot is not in use, 2 for the devices the check knows, else 1.
// Returns 0 or a 0x8092xxxx error.
long sub_00000001414B7460();   // 0x00000001414B7460
void sub_00000001414B7490();   // 0x00000001414B7490
long sub_00000001414B07B0(int nId);   // 0x00000001414B07B0

struct Slot_1414B0D10;
int sub_00000001414B0D10(int nId, Slot_1414B0D10** ppSlot, bool bUsedOnly);   // 0x00000001414B0D10

extern bool g_0000000141C5BBF2;   // 0x0000000141C5BBF2

bool sub_00000001414B14F0(unsigned short vendorId, unsigned short productId);   // 0x00000001414B14F0
struct DeviceSlot_1414AF5E0
{
    unsigned char bUsed;                    // 0x000
    unsigned char n001;                     // 0x001
    unsigned short nVendorId;               // 0x002
    unsigned short nProductId;              // 0x004
};

// 0x00000001414AF5E0
int sub_00000001414AF5E0(int nId, int* pKind)
{
    if (!(*(char*)&g_0000000141C5BBF2))
        return 0x80920005;
    if (!pKind)
        return 0x80920001;
    if (sub_00000001414B7460())
        return 0x809200FF;
    if (sub_00000001414B07B0(nId) < 0)
    {
        sub_00000001414B7490();
        return 0x80920003;
    }
    DeviceSlot_1414AF5E0* pSlot;
    int nResult = sub_00000001414B0D10(nId, reinterpret_cast<Slot_1414B0D10**>(&pSlot), false);
    if (nResult == 0)
    {
        if (pSlot->bUsed)
            *pKind = sub_00000001414B14F0(pSlot->nVendorId, pSlot->nProductId) ? 2 : 1;
        else
            *pKind = 0;
    }
    else
        nResult = 0x80920003;
    sub_00000001414B7490();
    return nResult;
}
