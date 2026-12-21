// Registers five generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_0000000140714120* g_0000000141E10208;   // 0x0000000141E10208
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E10218;   // 0x0000000141E10218
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E101F8;   // 0x0000000141E101F8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E10210;   // 0x0000000141E10210
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_0000000140714120* g_0000000141E10200;   // 0x0000000141E10200
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141F67790;   // 0x0000000141F67790
extern void* g_0000000141F67780;   // 0x0000000141F67780
extern void* g_0000000141F67788;   // 0x0000000141F67788
extern void* g_0000000141F67798;   // 0x0000000141F67798
extern void* g_0000000141F67758;   // 0x0000000141F67758

void sub_0000000141262CB0(void* p1, void* p2);   // 0x0000000141262CB0
void sub_0000000141262F50();   // 0x0000000141262F50
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000141262D40
void* sub_0000000141262D40(void* pArg1, void* pArg2)
{
    sub_0000000141262CB0(pArg1, pArg2);
    Deletable_0000000140714120* p1 = g_0000000141E10208;
    if (!p1) { sub_0000000141262F50(); p1 = g_0000000141E10208; }
    void* pN1 = g_0000000141F67790;
    void* pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN1, reinterpret_cast<Owned_140718EE0*>(p1));
    Deletable_0000000140714120* p2 = g_0000000141E10218;
    if (!p2) { sub_0000000141262F50(); p2 = g_0000000141E10218; }
    void* pN2 = g_0000000141F67780;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN2, reinterpret_cast<Owned_140718EE0*>(p2));
    Deletable_0000000140714120* p3 = g_0000000141E101F8;
    if (!p3) { sub_0000000141262F50(); p3 = g_0000000141E101F8; }
    void* pN3 = g_0000000141F67788;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN3, reinterpret_cast<Owned_140718EE0*>(p3));
    Deletable_0000000140714120* p4 = g_0000000141E10210;
    if (!p4) { sub_0000000141262F50(); p4 = g_0000000141E10210; }
    void* pN4 = g_0000000141F67798;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN4, reinterpret_cast<Owned_140718EE0*>(p4));
    Deletable_0000000140714120* p5 = g_0000000141E10200;
    if (!p5) { sub_0000000141262F50(); p5 = g_0000000141E10200; }
    void* pN5 = g_0000000141F67758;
    pReg = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pReg, pN5, reinterpret_cast<Owned_140718EE0*>(p5));
}
