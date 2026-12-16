extern void* g_0000000141D64E00[8];   // 0x0000000141D64E00

// 0x00000001415412D0
unsigned int sub_00000001415412D0(void* pCallback)
{
    int i = 0;
    do
    {
        void*& pSlot = g_0000000141D64E00[i];
        if (!pSlot)
        {
            pSlot = pCallback;
            return 0;
        }
        ++i;
    } while (i < 8);
    return 0x80010037u;
}
