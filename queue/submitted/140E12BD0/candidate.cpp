struct Entry_140E12BD0
{
    void* pKey;              // 0x00
    char pad8[0x68 - 8];
};

extern Entry_140E12BD0 g_00000001419CE180[19];   // 0x00000001419CE180
bool sub_0000000140E215D0(void* pKey, void* pOther);   // 0x0000000140E215D0

// The index of the first of the 19 table entries whose key matches, or -1.
// 0x0000000140E12BD0
int sub_0000000140E12BD0(void* pKey)
{
    for (int i = 0; i < 19; ++i)
    {
        if (sub_0000000140E215D0(g_00000001419CE180[i].pKey, pKey))
            return i;
    }
    return -1;
}
