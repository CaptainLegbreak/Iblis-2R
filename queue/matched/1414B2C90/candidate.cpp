extern void* g_0000000141C75C00[8];   // 0x0000000141C75C00

// 0x00000001414B2C90
unsigned int sub_00000001414B2C90(void* pCallback)
{
    int i = 0;
    do
    {
        void*& pSlot = g_0000000141C75C00[i];
        if (!pSlot)
        {
            pSlot = pCallback;
            return 0;
        }
        ++i;
    } while (i < 8);
    return 0x80010037u;
}
