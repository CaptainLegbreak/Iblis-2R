struct Entry_140D8E900
{
    void* pKey;              // 0x00
    char pad8[0x68 - 8];
};

extern Entry_140D8E900 g_00000001418DF1A0[19];   // 0x00000001418DF1A0
bool sub_0000000140D9D300(void* pKey, void* pOther);   // 0x0000000140D9D300

// The index of the first of the 19 table entries whose key matches, or -1.
// 0x0000000140D8E900
int sub_0000000140D8E900(void* pKey)
{
    for (int i = 0; i < 19; ++i)
    {
        if (sub_0000000140D9D300(g_00000001418DF1A0[i].pKey, pKey))
            return i;
    }
    return -1;
}
