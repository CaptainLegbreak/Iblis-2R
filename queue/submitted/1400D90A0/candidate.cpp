struct Owner_1400D90A0;
int sub_00000001401501D0(void* pContext, int nKey, int nDefault);   // 0x00000001401501D0
void sub_00000001400D8BB0(Owner_1400D90A0* pOwner, unsigned int nSlot, int nValue, bool bSecond);   // 0x00000001400D8BB0

struct Slot_1400D90A0
{
    char pad00[0xB8];
};

// Looks up the value for nKey; when found, applies it to the slot twice (first and second pass) with the slot's busy flag set.
// 0x00000001400D90A0
void sub_00000001400D90A0(Owner_1400D90A0* pOwner, unsigned int nSlot, int nKey)
{
    int nValue = sub_00000001401501D0(nullptr, nKey, -1);
    if (nValue == -1)
        return;
    char* pBusy = (char*)pOwner + (unsigned long long)nSlot * 0xB8 + 0xD6C;
    *pBusy = 1;
    sub_00000001400D8BB0(pOwner, nSlot, nValue, false);
    sub_00000001400D8BB0(pOwner, nSlot, nValue, true);
    *pBusy = 0;
}
