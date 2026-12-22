// Registers seven generated messages' default instances by name, building them on first use.
struct Deletable_0000000140714120 { virtual ~Deletable_0000000140714120(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_0000000140714120* g_141E100E0;   // 0x0000000141E100E0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E100F8;   // 0x0000000141E100F8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E100D0;   // 0x0000000141E100D0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E100E8;   // 0x0000000141E100E8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E100F0;   // 0x0000000141E100F0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E100C8;   // 0x0000000141E100C8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E100D8;   // 0x0000000141E100D8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_141F674D8;   // 0x0000000141F674D8
extern void* g_141F674C8;   // 0x0000000141F674C8
extern void* g_141F674A0;   // 0x0000000141F674A0
extern void* g_141F674F0;   // 0x0000000141F674F0
extern void* g_141F674D0;   // 0x0000000141F674D0
extern void* g_141F67510;   // 0x0000000141F67510
extern void* g_141F674B8;   // 0x0000000141F674B8
void sub_141244FB0(void* pArg1, void* pArg2);   // 0x0000000141244FB0
void sub_141245310();   // 0x0000000141245310
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141245040
void* sub_0000000141245040(void* pArg1, void* pArg2)
{
    sub_141244FB0(pArg1, pArg2);
    Deletable_0000000140714120* d; void* n; void* r;
    d = g_141E100E0; if (!d) { sub_141245310(); d = g_141E100E0; } n = g_141F674D8; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E100F8; if (!d) { sub_141245310(); d = g_141E100F8; } n = g_141F674C8; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E100D0; if (!d) { sub_141245310(); d = g_141E100D0; } n = g_141F674A0; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E100E8; if (!d) { sub_141245310(); d = g_141E100E8; } n = g_141F674F0; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E100F0; if (!d) { sub_141245310(); d = g_141E100F0; } n = g_141F674D0; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E100C8; if (!d) { sub_141245310(); d = g_141E100C8; } n = g_141F67510; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E100D8; if (!d) { sub_141245310(); d = g_141E100D8; } n = g_141F674B8; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
