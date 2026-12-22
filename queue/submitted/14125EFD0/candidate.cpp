// Registers seven generated messages' default instances by name, building them on first use.
struct Deletable_0000000140714120 { virtual ~Deletable_0000000140714120(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_0000000140714120* g_141E101E8;   // 0x0000000141E101E8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E101C0;   // 0x0000000141E101C0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E101E0;   // 0x0000000141E101E0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E101F0;   // 0x0000000141E101F0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E101C8;   // 0x0000000141E101C8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E101D8;   // 0x0000000141E101D8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E101D0;   // 0x0000000141E101D0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_141F67728;   // 0x0000000141F67728
extern void* g_141F676E8;   // 0x0000000141F676E8
extern void* g_141F676D8;   // 0x0000000141F676D8
extern void* g_141F67700;   // 0x0000000141F67700
extern void* g_141F67730;   // 0x0000000141F67730
extern void* g_141F676D0;   // 0x0000000141F676D0
extern void* g_141F67708;   // 0x0000000141F67708
void sub_14125EF40(void* pArg1, void* pArg2);   // 0x000000014125EF40
void sub_14125F2A0();   // 0x000000014125F2A0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014125EFD0
void* sub_000000014125EFD0(void* pArg1, void* pArg2)
{
    sub_14125EF40(pArg1, pArg2);
    Deletable_0000000140714120* d; void* n; void* r;
    d = g_141E101E8; if (!d) { sub_14125F2A0(); d = g_141E101E8; } n = g_141F67728; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E101C0; if (!d) { sub_14125F2A0(); d = g_141E101C0; } n = g_141F676E8; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E101E0; if (!d) { sub_14125F2A0(); d = g_141E101E0; } n = g_141F676D8; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E101F0; if (!d) { sub_14125F2A0(); d = g_141E101F0; } n = g_141F67700; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E101C8; if (!d) { sub_14125F2A0(); d = g_141E101C8; } n = g_141F67730; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E101D8; if (!d) { sub_14125F2A0(); d = g_141E101D8; } n = g_141F676D0; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E101D0; if (!d) { sub_14125F2A0(); d = g_141E101D0; } n = g_141F67708; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
