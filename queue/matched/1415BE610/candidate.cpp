// Ported from D2R 93847 0x0000000141C91330 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// D2R-only: an exit-time cleanup of two globals: the first only when set. Written from the disassembly.

extern void* g_0000000141D1C9F0;   // 0x0000000141D1C9F0
extern char g_0000000141D1C8E8[0x108];   // 0x0000000141D1C8E8

struct D2Object140BBEC50Strc;
void sub_0000000140BBEC50(D2Object140BBEC50Strc** ppObject);   // 0x0000000140BBEC50
struct Object_140684FF0;
void sub_0000000140684FF0(Object_140684FF0* pObject);   // 0x0000000140684FF0

// 0x00000001415BE610
void sub_00000001415BE610()
{
    if (g_0000000141D1C9F0)
    {
        sub_0000000140BBEC50(reinterpret_cast<D2Object140BBEC50Strc**>(&g_0000000141D1C9F0));
    }
    sub_0000000140684FF0(reinterpret_cast<Object_140684FF0*>(g_0000000141D1C8E8));
}
