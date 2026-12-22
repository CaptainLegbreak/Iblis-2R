// Registers nine generated messages' default instances by name, building them on first use.
struct Deletable_0000000140714120 { virtual ~Deletable_0000000140714120(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_0000000140714120* g_141E0FF68;   // 0x0000000141E0FF68
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FF48;   // 0x0000000141E0FF48
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FF58;   // 0x0000000141E0FF58
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FF60;   // 0x0000000141E0FF60
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FF80;   // 0x0000000141E0FF80
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FF50;   // 0x0000000141E0FF50
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FF88;   // 0x0000000141E0FF88
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FF78;   // 0x0000000141E0FF78
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FF70;   // 0x0000000141E0FF70
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_141F671E8;   // 0x0000000141F671E8
extern void* g_141F67168;   // 0x0000000141F67168
extern void* g_141F671B8;   // 0x0000000141F671B8
extern void* g_141F671A0;   // 0x0000000141F671A0
extern void* g_141F671D8;   // 0x0000000141F671D8
extern void* g_141F67178;   // 0x0000000141F67178
extern void* g_141F67188;   // 0x0000000141F67188
extern void* g_141F67180;   // 0x0000000141F67180
extern void* g_141F671C0;   // 0x0000000141F671C0
void sub_14121CF70(void* pArg1, void* pArg2);   // 0x000000014121CF70
void sub_14121D380();   // 0x000000014121D380
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014121D000
void* sub_000000014121D000(void* pArg1, void* pArg2)
{
    sub_14121CF70(pArg1, pArg2);
    Deletable_0000000140714120* d; void* n; void* r;
    d = g_141E0FF68; if (!d) { sub_14121D380(); d = g_141E0FF68; } n = g_141F671E8; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF48; if (!d) { sub_14121D380(); d = g_141E0FF48; } n = g_141F67168; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF58; if (!d) { sub_14121D380(); d = g_141E0FF58; } n = g_141F671B8; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF60; if (!d) { sub_14121D380(); d = g_141E0FF60; } n = g_141F671A0; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF80; if (!d) { sub_14121D380(); d = g_141E0FF80; } n = g_141F671D8; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF50; if (!d) { sub_14121D380(); d = g_141E0FF50; } n = g_141F67178; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF88; if (!d) { sub_14121D380(); d = g_141E0FF88; } n = g_141F67188; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF78; if (!d) { sub_14121D380(); d = g_141E0FF78; } n = g_141F67180; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FF70; if (!d) { sub_14121D380(); d = g_141E0FF70; } n = g_141F671C0; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
