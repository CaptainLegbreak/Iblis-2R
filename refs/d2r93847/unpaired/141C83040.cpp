// Exit-time destructor of a global array of 32 entries (0x42010 bytes each, 0x142AAF650): deletes each entry's lock.
// Written as a plain function (stands for the compiler's atexit destructor).

struct D2LogLockStrc;

struct sub_0000000141C83040_Entry
{
    unsigned char aData[0x42010];
};

extern sub_0000000141C83040_Entry g_0000000142AAF650[32];   // 0x0000000142AAF650
void sub_0000000140078D20_DeleteLock(D2LogLockStrc* pLock);   // 0x0000000140078D20

// 0x0000000141C83040
void sub_0000000141C83040()
{
    for (int i = 0; i < 32; ++i)
    {
        sub_0000000140078D20_DeleteLock(reinterpret_cast<D2LogLockStrc*>(&g_0000000142AAF650[i]));
    }
}
