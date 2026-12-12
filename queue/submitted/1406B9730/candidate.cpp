// Wraps a three-way counter back into range, then refreshes the owner in two steps.
struct sub_00000001406B9730_Owner
{
    char unk0x000[0xA88];
    int nCycle;   // +0xA88
};

void sub_00000001406B97E0(sub_00000001406B9730_Owner* pThis);   // 0x00000001406B97E0
void sub_000000014066CD70(sub_00000001406B9730_Owner* pThis);   // 0x000000014066CD70

// 0x00000001406B9730
void sub_00000001406B9730(sub_00000001406B9730_Owner* pThis)
{
    pThis->nCycle %= 3;
    sub_00000001406B97E0(pThis);
    sub_000000014066CD70(pThis);
}
