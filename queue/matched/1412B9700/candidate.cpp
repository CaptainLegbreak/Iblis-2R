// Registers six generated messages' default instances by name, building them on first use.
struct Deletable_0000000140714120 { virtual ~Deletable_0000000140714120(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_0000000140714120* g_141E10518;   // 0x0000000141E10518
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E10520;   // 0x0000000141E10520
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E10510;   // 0x0000000141E10510
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E10530;   // 0x0000000141E10530
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E10538;   // 0x0000000141E10538
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E10528;   // 0x0000000141E10528
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_141F67E90;   // 0x0000000141F67E90
extern void* g_141F67E78;   // 0x0000000141F67E78
extern void* g_141F67E30;   // 0x0000000141F67E30
extern void* g_141F67E50;   // 0x0000000141F67E50
extern void* g_141F67E68;   // 0x0000000141F67E68
extern void* g_141F67E80;   // 0x0000000141F67E80
void sub_1412B9670(void* pArg1, void* pArg2);   // 0x00000001412B9670
void sub_1412B9970();   // 0x00000001412B9970
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001412B9700
void* sub_00000001412B9700(void* pArg1, void* pArg2)
{
    sub_1412B9670(pArg1, pArg2);
    Deletable_0000000140714120* d; void* n; void* r;
    d = g_141E10518; if (!d) { sub_1412B9970(); d = g_141E10518; } n = g_141F67E90; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10520; if (!d) { sub_1412B9970(); d = g_141E10520; } n = g_141F67E78; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10510; if (!d) { sub_1412B9970(); d = g_141E10510; } n = g_141F67E30; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10530; if (!d) { sub_1412B9970(); d = g_141E10530; } n = g_141F67E50; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10538; if (!d) { sub_1412B9970(); d = g_141E10538; } n = g_141F67E68; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E10528; if (!d) { sub_1412B9970(); d = g_141E10528; } n = g_141F67E80; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
