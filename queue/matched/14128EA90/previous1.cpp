// Registers nine generated messages' default instances by name, building them on first use.
struct Deletable_0000000140714120 { virtual ~Deletable_0000000140714120(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_0000000140714120* g_141E103D8;   // 0x0000000141E103D8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E103B8;   // 0x0000000141E103B8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E103A0;   // 0x0000000141E103A0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E103A8;   // 0x0000000141E103A8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E103D0;   // 0x0000000141E103D0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E103E0;   // 0x0000000141E103E0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E103B0;   // 0x0000000141E103B0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E103C0;   // 0x0000000141E103C0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E103C8;   // 0x0000000141E103C8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_141F67B10;   // 0x0000000141F67B10
extern void* g_141F67B38;   // 0x0000000141F67B38
extern void* g_141F67B88;   // 0x0000000141F67B88
extern void* g_141F67AF0;   // 0x0000000141F67AF0
extern void* g_141F67B30;   // 0x0000000141F67B30
extern void* g_141F67B80;   // 0x0000000141F67B80
extern void* g_141F67B68;   // 0x0000000141F67B68
extern void* g_141F67B28;   // 0x0000000141F67B28
extern void* g_141F67B60;   // 0x0000000141F67B60
void sub_14128EA00(void* pArg1, void* pArg2);   // 0x000000014128EA00
void sub_14128EEF0();   // 0x000000014128EEF0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014128EA90
void* sub_000000014128EA90(void* pArg1, void* pArg2)
{
    sub_14128EA00(pArg1, pArg2);
    Deletable_0000000140714120* d; void* n; void* r;
    d = g_141E103D8; if (!d) { sub_14128EEF0(); d = g_141E103D8; } n = g_141F67B10; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E103B8; if (!d) { sub_14128EEF0(); d = g_141E103B8; } n = g_141F67B38; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E103A0; if (!d) { sub_14128EEF0(); d = g_141E103A0; } n = g_141F67B88; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E103A8; if (!d) { sub_14128EEF0(); d = g_141E103A8; } n = g_141F67AF0; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E103D0; if (!d) { sub_14128EEF0(); d = g_141E103D0; } n = g_141F67B30; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E103E0; if (!d) { sub_14128EEF0(); d = g_141E103E0; } n = g_141F67B80; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E103B0; if (!d) { sub_14128EEF0(); d = g_141E103B0; } n = g_141F67B68; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E103C0; if (!d) { sub_14128EEF0(); d = g_141E103C0; } n = g_141F67B28; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E103C8; if (!d) { sub_14128EEF0(); d = g_141E103C8; } n = g_141F67B60; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
