struct Object_1400E7330
{
    char unk0x00[0xC];
    int nActive;                            // 0x0C
};

extern bool g_0000000141EDB052;   // 0x0000000141EDB052
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
void sub_00000001400E3B70(unsigned char nVersion, int nId, int nFlags);   // 0x00000001400E3B70

// The first time an active object comes through, runs entries 0x219 to 0x21B once; always returns true.
// 0x00000001400E7330
bool sub_00000001400E7330(Object_1400E7330* pObject)
{
    if (pObject && pObject->nActive && !g_0000000141EDB052)
    {
        g_0000000141EDB052 = true;
        sub_00000001400E3B70(g_0000000141D67CD0, 0x219, 0);
        sub_00000001400E3B70(g_0000000141D67CD0, 0x21A, 0);
        sub_00000001400E3B70(g_0000000141D67CD0, 0x21B, 0);
    }
    return true;
}
