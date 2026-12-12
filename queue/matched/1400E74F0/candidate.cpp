extern bool g_0000000141EDB051;   // 0x0000000141EDB051
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
void sub_00000001400E3B70(unsigned char nSource, int nCode, int nFlags);   // 0x00000001400E3B70

struct Object_00000001400E74F0 { char pad0[0xC]; int nCount; };

// 0x00000001400E74F0
bool sub_00000001400E74F0(Object_00000001400E74F0* pObject)
{
    if (pObject && pObject->nCount && !g_0000000141EDB051)
    {
        g_0000000141EDB051 = true;
        sub_00000001400E3B70(g_0000000141D67CD0, 0xD3, 1);
    }
    return true;
}
