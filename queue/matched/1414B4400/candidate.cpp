extern void* g_0000000141C75C00[];   // 0x0000000141C75C00

// 0x00000001414B4400
unsigned int sub_00000001414B4400(void* pItem)
{
    int i = 0;
    void** p = g_0000000141C75C00;
    do
    {
        void** pSlot = &g_0000000141C75C00[i];
        if (*p == pItem)
        {
            *pSlot = nullptr;
            return 0;
        }
        ++i;
        ++p;
    } while (i < 8);
    return 0x80010037;
}
