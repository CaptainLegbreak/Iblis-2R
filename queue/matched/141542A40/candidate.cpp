extern void* g_0000000141D64E00[];   // 0x0000000141D64E00

// 0x0000000141542A40
unsigned int sub_0000000141542A40(void* pItem)
{
    int i = 0;
    void** p = g_0000000141D64E00;
    do
    {
        void** pSlot = &g_0000000141D64E00[i];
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
