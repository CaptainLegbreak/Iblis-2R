// Fills a device info record for the device with this id: rate (/100), two 16-bit and two 8-bit fields and a valid
// flag when the slot is in use and has its data, and always the byte at +1. Returns 0 or a 0x8092xxxx error.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
long sub_0000000141545AA0();   // 0x0000000141545AA0
void sub_0000000141545AD0();   // 0x0000000141545AD0
long sub_000000014153EDF0(int nId);   // 0x000000014153EDF0

struct Slot_14153F350;
int sub_000000014153F350(int nId, Slot_14153F350** ppSlot, bool bUsedOnly);   // 0x000000014153F350

extern bool g_0000000141D4ADF2;   // 0x0000000141D4ADF2

struct DeviceSlot_14153DAD0
{
    unsigned char bUsed;                    // 0x000
    unsigned char n001;                     // 0x001
    char pad002[0x148 - 0x002];
    unsigned int nRate;                     // 0x148
    unsigned short n14C;                    // 0x14C
    unsigned short n14E;                    // 0x14E
    unsigned char n150;                     // 0x150
    unsigned char n151;                     // 0x151
    char pad152[0x160 - 0x152];
    void* p160;                             // 0x160
};

struct DeviceInfo_14153DAD0
{
    float fRate;                            // 0x00
    unsigned short n04;                     // 0x04
    unsigned short n06;                     // 0x06
    unsigned char n08;                      // 0x08
    unsigned char n09;                      // 0x09
    unsigned char n0A;                      // 0x0A
    unsigned char n0B;                      // 0x0B
    bool bValid;                            // 0x0C
    char pad0D[0x1C - 0x0D];
};

// 0x000000014153DAD0
int sub_000000014153DAD0(int nId, DeviceInfo_14153DAD0* pInfo)
{
    if (!(*(char*)&g_0000000141D4ADF2))
        return 0x80920005;
    if (!pInfo)
        return 0x80920001;
    if (sub_0000000141545AA0())
        return 0x809200FF;
    if (sub_000000014153EDF0(nId) < 0)
    {
        sub_0000000141545AD0();
        return 0x80920003;
    }
    int nResult;
    DeviceSlot_14153DAD0* pSlot;
    if (sub_000000014153F350(nId, reinterpret_cast<Slot_14153F350**>(&pSlot), false) == 0)
    {
        memset(&pInfo->fRate, 0, 8);
        memset(&pInfo->n08, 0, 8);
        memset(&pInfo->pad0D[3], 0, 12);
        if (pSlot->bUsed && pSlot->p160)
        {
            pInfo->fRate = (float)pSlot->nRate / 100.0f;
            pInfo->n04 = pSlot->n14C;
            pInfo->n06 = pSlot->n14E;
            pInfo->n08 = pSlot->n150;
            pInfo->n09 = pSlot->n151;
            pInfo->n0B = pSlot->n001;
            pInfo->bValid = true;
        }
        else
            pInfo->n0B = pSlot->n001;
        nResult = 0;
    }
    else
    {
        nResult = 0x80920003;
    }
    sub_0000000141545AD0();
    return nResult;
}
