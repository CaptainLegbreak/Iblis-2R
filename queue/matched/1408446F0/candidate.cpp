// The Debug build's source for this function (Iblis-2R-Debug 0x143125980) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_142B782F0 {
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x08];
};

extern char g_0000000141C1C460[];   // 0x0000000141C1C460

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams()
{
    return &(*(D2ClientGlobalsStrc*)g_0000000141C1C460);
}

}
namespace dbg_143286110 {
struct Registry_1409A3300;
void sub_00000001409A3300(Registry_1409A3300*, int, void*);   // 0x00000001409A3300
static __forceinline void Call_sub_00000001409A3300(void* a0, int a1, void* a2, void* a3) { sub_00000001409A3300((Registry_1409A3300*)a0, a1, (void*)a2); }

static __forceinline void sub_0000000143286110(void* pArg1, void* pArg2)
{
    Call_sub_00000001409A3300(pArg1, 19, pArg2, nullptr);
}

}
namespace dbg_142EC05D0 {
struct Object_142EC0070;
struct Object_142EC0070
{
    char _unk0x00[0x1070];
    unsigned char n1070;                    // 0x1070
};

static __forceinline void sub_0000000143286110(void* a0, void* a1) { dbg_143286110::sub_0000000143286110((void*)a0, (void*)a1); }

static __forceinline void sub_0000000142EC05D0(Object_142EC0070* pArg1, void* pArg2)
{
    void* pLocal1 = &pArg1->n1070;
    sub_0000000143286110(pLocal1, pArg2);
}

}
struct Object_143125980;
struct Owner_1409143E0;
struct sub_0000000142E707A0_Record;
struct Object_143125980
{
    char _unk0x00[0x5C0];
    void* p5C0;                             // 0x5C0
    void* p5C8;                             // 0x5C8
    unsigned char n5D0;                     // 0x5D0
    char _unk0x5D1[0x267];
    unsigned char n838;                     // 0x838
};
struct sub_0000000142E707A0_Record
{
    char _unk0x00[0x348];
    unsigned char n348;                     // 0x348
};

static __forceinline sub_0000000142E707A0_Record* sub_0000000142B782F0() { return (sub_0000000142E707A0_Record*)dbg_142B782F0::GetGlobalInitParams(); }
void sub_00000001407E4300(void*);   // 0x00000001407E4300
// iblis: differs the debug build's source gives it this prototype
void Add(void*, void*);   // 0x000000014088FB00
// iblis: differs the debug build's source gives it this prototype
static __forceinline void sub_0000000142EC05D0(void* a0, void* a1) { dbg_142EC05D0::sub_0000000142EC05D0((dbg_142EC05D0::Object_142EC0070*)a0, (void*)a1); }
void sub_00000001409143E0(Owner_1409143E0*);   // 0x00000001409143E0

// 0x00000001408446F0
void sub_00000001408446F0(Object_143125980* pArg1)
{ struct PW_pArg1 { Object_143125980* v; }; PW_pArg1 l_pArg1; l_pArg1.v = pArg1;
    if (l_pArg1.v->p5C8)
    {
        sub_0000000142E707A0_Record* pLocal1 = sub_0000000142B782F0();
        void* pLocal2 = &pLocal1->n348;
        sub_0000000142EC05D0(pLocal2, l_pArg1.v->p5C8);
        void* pLocal3 = &pLocal1->n348;
        Add(pLocal3, l_pArg1.v->p5C0);
        l_pArg1.v->p5C0 = nullptr;
        sub_00000001409143E0((Owner_1409143E0*)(&l_pArg1.v->n5D0));
        sub_00000001409143E0((Owner_1409143E0*)(&l_pArg1.v->n838));
    }
    sub_00000001407E4300(&l_pArg1.v->n838);
    sub_00000001407E4300(&l_pArg1.v->n5D0);
}
