// Registers nine generated messages' default instances by name, building them on first use.
struct Deletable_0000000140714120 { virtual ~Deletable_0000000140714120(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Deletable_0000000140714120* g_141E0FDE0;   // 0x0000000141E0FDE0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FDB8;   // 0x0000000141E0FDB8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FDE8;   // 0x0000000141E0FDE8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FDF0;   // 0x0000000141E0FDF0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FDF8;   // 0x0000000141E0FDF8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FDD0;   // 0x0000000141E0FDD0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FDC0;   // 0x0000000141E0FDC0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FDC8;   // 0x0000000141E0FDC8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_141E0FDD8;   // 0x0000000141E0FDD8
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_141F66E80;   // 0x0000000141F66E80
extern void* g_141F66E38;   // 0x0000000141F66E38
extern void* g_141F66E20;   // 0x0000000141F66E20
extern void* g_141F66E58;   // 0x0000000141F66E58
extern void* g_141F66E98;   // 0x0000000141F66E98
extern void* g_141F66E18;   // 0x0000000141F66E18
extern void* g_141F66E48;   // 0x0000000141F66E48
extern void* g_141F66E28;   // 0x0000000141F66E28
extern void* g_141F66E88;   // 0x0000000141F66E88
void sub_1411F94C0(void* pArg1, void* pArg2);   // 0x00000001411F94C0
void sub_1411F98D0();   // 0x00000001411F98D0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x00000001411F9550
void* sub_00000001411F9550(void* pArg1, void* pArg2)
{
    sub_1411F94C0(pArg1, pArg2);
    Deletable_0000000140714120* d; void* n; void* r;
    d = g_141E0FDE0; if (!d) { sub_1411F98D0(); d = g_141E0FDE0; } n = g_141F66E80; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FDB8; if (!d) { sub_1411F98D0(); d = g_141E0FDB8; } n = g_141F66E38; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FDE8; if (!d) { sub_1411F98D0(); d = g_141E0FDE8; } n = g_141F66E20; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FDF0; if (!d) { sub_1411F98D0(); d = g_141E0FDF0; } n = g_141F66E58; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FDF8; if (!d) { sub_1411F98D0(); d = g_141E0FDF8; } n = g_141F66E98; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FDD0; if (!d) { sub_1411F98D0(); d = g_141E0FDD0; } n = g_141F66E18; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FDC0; if (!d) { sub_1411F98D0(); d = g_141E0FDC0; } n = g_141F66E48; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FDC8; if (!d) { sub_1411F98D0(); d = g_141E0FDC8; } n = g_141F66E28; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E0FDD8; if (!d) { sub_1411F98D0(); d = g_141E0FDD8; } n = g_141F66E88; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
