struct Owner_14049B870
{
    unsigned char aUnknown000[0x178];
    void* pQueue;                   // 0x178
};

void sub_0000000140610380(void* pQueue);   // 0x0000000140610380
void sub_00000001406100A0(void* pQueue);   // 0x00000001406100A0
void sub_000000014049AD50(Owner_14049B870* pOwner);   // 0x000000014049AD50
extern int g_0000000141C814A4;   // 0x0000000141C814A4
extern int g_0000000141D26560;   // 0x0000000141D26560
extern int g_0000000141D265A0;   // 0x0000000141D265A0

// Resets the queue, steps it once per entry of the active count (chosen by the mode), then refreshes the owner.
// 0x000000014049B870
void sub_000000014049B870(Owner_14049B870* pOwner)
{
    sub_0000000140610380(pOwner->pQueue);
    int i = 0;
    unsigned long long* pCount = g_0000000141C814A4 == 1 ? ((unsigned long long*)&g_0000000141D26560) : ((unsigned long long*)&g_0000000141D265A0);
    for (; i < *pCount; ++i)
        sub_00000001406100A0(pOwner->pQueue);
    sub_000000014049AD50(pOwner);
}
