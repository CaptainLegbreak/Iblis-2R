// Ported from D2R 93847 0x0000000141C91330 by tools/port93847.py (pair: same code, exact). The 93847 comments below are kept.
// D2R-only: an exit-time cleanup of two globals: the first only when set. Written from the disassembly.

extern void* g_0000000141C2D840;   // 0x0000000141C2D840
struct Object_140615610;
extern Object_140615610 g_0000000141C2D738;   // 0x0000000141C2D738

struct D2Object140B44940Strc;
void sub_0000000140B44940(D2Object140B44940Strc** ppObject);   // 0x0000000140B44940
struct Object_140615610;
void sub_0000000140615610(Object_140615610* pObject);   // 0x0000000140615610

// 0x000000014152FE70
void sub_000000014152FE70()
{
    if (g_0000000141C2D840)
    {
        sub_0000000140B44940(reinterpret_cast<D2Object140B44940Strc**>(&g_0000000141C2D840));
    }
    sub_0000000140615610(&g_0000000141C2D738);
}
