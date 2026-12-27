// The Debug build's source for this function (Iblis-2R-Debug 0x143C5DC20) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140ADECA0 {
static __forceinline bool sub_0000000140ADECA0(unsigned short nArg1)
{
    return (nArg1 & 0x40) != 0 ? true : false;
}

}
namespace dbg_140BE1320 {
static __forceinline int sub_0000000140BE1320(unsigned short nArg1)
{
    return (nArg1 & 0x1F00) >> 8;
}

}
namespace dbg_140BE1340 {
enum class Byte : unsigned char {};

static __forceinline int sub_0000000140BE1320(unsigned short a0) { return dbg_140BE1320::sub_0000000140BE1320((unsigned short)a0); }

static __forceinline unsigned char sub_0000000140BE1340(unsigned short nArg1, unsigned char nArg2)
{
    return (unsigned char)(Byte(nArg2) == Byte(1) ? sub_0000000140BE1320(nArg1) >= 8 ? 1 : 0 : sub_0000000140BE1320(nArg1) >= 10 ? 1 : 0);
}

}
namespace dbg_140BE13D0 {
enum class Byte : unsigned char {};

static __forceinline int sub_0000000140BE1320(unsigned short a0) { return dbg_140BE1320::sub_0000000140BE1320((unsigned short)a0); }

static __forceinline unsigned char sub_0000000140BE13D0(unsigned short nArg1, unsigned char nArg2)
{
    return (unsigned char)(Byte(nArg2) == Byte(1) ? sub_0000000140BE1320(nArg1) >= 4 ? 1 : 0 : sub_0000000140BE1320(nArg1) >= 5 ? 1 : 0);
}

}
namespace dbg_143C600B0 {
static __forceinline unsigned char sub_0000000140BE1340(unsigned short a0, unsigned char a1) { return (unsigned char)dbg_140BE1340::sub_0000000140BE1340((unsigned short)a0, (unsigned char)a1); }
static __forceinline unsigned char sub_0000000140BE13D0(unsigned short a0, unsigned char a1) { return (unsigned char)dbg_140BE13D0::sub_0000000140BE13D0((unsigned short)a0, (unsigned char)a1); }

static __forceinline int sub_0000000143C600B0(unsigned short nArg1, unsigned int nArg2, unsigned char nArg3)
{
    unsigned int nLocal1 = nArg2 <= 2 && nArg2 >= 0 ? nArg2 : 0;
    if (nLocal1 == 2 && !sub_0000000140BE1340(nArg1, nArg3))
        nLocal1 = 1;
    if (nLocal1 == 1 && !sub_0000000140BE13D0(nArg1, nArg3))
        nLocal1 = 0;
    return nLocal1;
}

}
namespace dbg_143CE15A0 {
enum class Byte : unsigned char {};
struct Object_143CE15A0;
struct Object_143CE15A0_1;
struct Object_143CE15A0_2;
struct Object_143CE15A0_2
{
    bool b00;                               // 0x00
    char _unk0x01[0x1];
};
struct Object_143CE15A0_1
{
    bool b00;                               // 0x00
    char _unk0x01[0x1];
};
struct Object_143CE15A0
{
    char _unk0x00[0x228];
    Object_143CE15A0_1 at228[1];            // 0x228
    char _unk0x22A[0x4];
    Object_143CE15A0_2 at22E[1];            // 0x22E
};

static __forceinline bool sub_0000000143CE15A0(Object_143CE15A0* pArg1, unsigned char nArg2, int nArg3)
{
    switch (Byte(nArg2))
    {
    case Byte(2):
        return pArg1->at228[(unsigned long long)(unsigned int)nArg3].b00;
    case Byte(3):
        return pArg1->at22E[(unsigned long long)(unsigned int)nArg3].b00;
    }
    return false;
}

}
namespace dbg_143CE1600 {
struct Object_143CE1600;
struct Object_143CE1600_1;
struct Object_143CE1600_2;
struct Object_143CE1600_1
{
    char _unk0x00[0x1];
    unsigned char n01;                  // 0x01
};
struct Object_143CE1600_2
{
    char _unk0x00[0x1];
    unsigned char n01;                  // 0x01
};
struct Object_143CE1600
{
    char _unk0x00[0x228];
    Object_143CE1600_1 a228[3];
    Object_143CE1600_2 a22E[1];
};

static __forceinline bool sub_0000000143CE1600(Object_143CE1600* pArg1, unsigned char nArg2, unsigned int nArg3)
{
    switch (nArg2)
    {
    case 2:
        return *(bool*)&pArg1->a228[nArg3].n01;
    case 3:
        return *(bool*)&pArg1->a22E[nArg3].n01;
    default:
        return false;
    }
}

}
enum class Byte : unsigned char {};
struct sub_0000000143CA1600_Record;
struct sub_0000000143CA1600_Record
{
    char _unk0x00[0x50B340];
    unsigned char tMember50B340;            // 0x50B340
};

static __forceinline bool sub_0000000140ADECA0(unsigned short a0) { return dbg_140ADECA0::sub_0000000140ADECA0((unsigned short)a0); }
static __forceinline int sub_0000000143C600B0(unsigned short a0, unsigned int a1, unsigned char a2) { return dbg_143C600B0::sub_0000000143C600B0((unsigned short)a0, (unsigned int)a1, (unsigned char)a2); }
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
static __forceinline sub_0000000143CA1600_Record* Call_sub_0000000140B8B7B0() { return (sub_0000000143CA1600_Record*)sub_0000000140B8B7B0(); }
static __forceinline bool sub_0000000143CE15A0(void* a0, unsigned char a1, int a2) { return dbg_143CE15A0::sub_0000000143CE15A0((dbg_143CE15A0::Object_143CE15A0*)a0, (unsigned char)a1, a2); }
static __forceinline bool sub_0000000143CE1600(void* a0, unsigned char a1, int a2) { return dbg_143CE1600::sub_0000000143CE1600((dbg_143CE1600::Object_143CE1600*)a0, (unsigned char)a1, (unsigned int)a2); }

// 0x0000000140B888E0
unsigned char sub_0000000140B888E0(unsigned short nArg1, unsigned char nArg2)
{
    if (Byte(nArg2) == Byte(1))
        return 0;
    int nLocal1 = sub_0000000143C600B0(nArg1, 2, nArg2);
    bool bLocal2 = sub_0000000140ADECA0(nArg1);
    if (bLocal2)
    {
        struct W_pLocal3_3 { void* v; }; W_pLocal3_3 w_pLocal3; w_pLocal3.v = &Call_sub_0000000140B8B7B0()->tMember50B340; void*& pLocal3 = w_pLocal3.v;
        return sub_0000000143CE15A0(pLocal3, nArg2, nLocal1);
    }
    else
    {
        void* o_pLocal4 = &Call_sub_0000000140B8B7B0()->tMember50B340;
        void*& pLocal4 = o_pLocal4;
        return sub_0000000143CE1600(pLocal4, nArg2, nLocal1);
    }
}
