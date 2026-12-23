// Checks a pending entry: with nothing pending returns 0; a missing entry or one in state 4 is finished off (returns 2), otherwise it is still busy (returns 1).
extern int g_00000001419F6FF4;   // 0x00000001419F6FF4
void sub_0000000140833240();   // 0x0000000140833240
struct Registry_1408342B0;
void sub_000000014058FBD0(Registry_1408342B0* pRegistry, unsigned int nEntity);   // 0x000000014058FBD0

struct Entry_14082C970
{
    char unk0x00[0xC8];
    volatile unsigned char nState;          // 0xC8 (written by another thread)
};

// 0x000000014082C970
int sub_000000014082C970(void* pOwner, unsigned int nId, Entry_14082C970** ppEntry, int bForce)
{
    if (!bForce && g_00000001419F6FF4 <= 0)
        return 0;
    Entry_14082C970* pEntry = *ppEntry;
    if (!pEntry)
    {
        sub_0000000140833240();
        sub_000000014058FBD0((Registry_1408342B0*)pOwner, nId);
        --g_00000001419F6FF4;
        return 2;
    }
    if (pEntry->nState == 4)
    {
        sub_0000000140833240();
        --g_00000001419F6FF4;
        return 2;
    }
    return 1;
}
