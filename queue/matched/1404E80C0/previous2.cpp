struct Owner_1404E80C0
{
    unsigned char aUnknown000[0x178];
    void* pQueue;                   // 0x178
};

void sub_000000014067FCD0(void* pQueue);   // 0x000000014067FCD0
void sub_000000014067F9F0(void* pQueue);   // 0x000000014067F9F0
void sub_00000001404E75A0(Owner_1404E80C0* pOwner);   // 0x00000001404E75A0
extern int g_0000000141D706B0;   // 0x0000000141D706B0
extern int g_0000000141E157E0;   // 0x0000000141E157E0
// iblis: differs read here as a 64-bit count (cmp qword); the int declarations only touch its low half
extern int g_0000000141E15820;   // 0x0000000141E15820
// iblis: differs read here as a 64-bit count (cmp qword); the int declarations only touch its low half

// Resets the queue, steps it once per entry of the active count (chosen by the mode), then refreshes the owner.
// 0x00000001404E80C0
void sub_00000001404E80C0(Owner_1404E80C0* pOwner)
{
    sub_000000014067FCD0(pOwner->pQueue);
    int i = 0;
    unsigned long long* pCount = g_0000000141D706B0 == 1 ? ((unsigned long long*)&g_0000000141E157E0) : ((unsigned long long*)&g_0000000141E15820);
    for (; i < *pCount; ++i)
        sub_000000014067F9F0(pOwner->pQueue);
    sub_00000001404E75A0(pOwner);
}
