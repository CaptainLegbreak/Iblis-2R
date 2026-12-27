// The Debug build's source for this function (Iblis-2R-Debug 0x140DCBA30) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140B990D0 {
static __forceinline bool sub_0000000140B990D0()
{
    return false;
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
enum class Byte : unsigned char {};
struct Object_140DCBA30;
struct Object_140DCBA30
{
    char _unk0x00[0x106];
    unsigned char n106;                     // 0x106
    char _unk0x107[0x5551];
    int n5668;                              // 0x5668
};

static __forceinline bool sub_0000000140B990D0() { return dbg_140B990D0::sub_0000000140B990D0(); }
static __forceinline bool sub_0000000140BE1340(unsigned short a0, unsigned char a1) { return (bool)dbg_140BE1340::sub_0000000140BE1340((unsigned short)a0, (unsigned char)a1); }
static __forceinline bool sub_0000000140BE13D0(unsigned short a0, unsigned char a1) { return (bool)dbg_140BE13D0::sub_0000000140BE13D0((unsigned short)a0, (unsigned char)a1); }

// 0x0000000140357EE0
int sub_0000000140357EE0(Object_140DCBA30* pArg1, unsigned short nArg2, unsigned char nArg3, void* pArg4, unsigned char nArg5, unsigned char nArg6)
{
    if (nArg6 && nArg6 != 255 && nArg6 > sub_0000000140B990D0())
        return nArg2 & 0x40 ? 25 : 26;
    if (!(pArg1->n5668 & 0x200000) && nArg2 & 0x40 && sub_0000000140B990D0() == nArg6)
        return 25;
    if (pArg1->n5668 & 0x200000 && (!(nArg2 & 0x40) || sub_0000000140B990D0() != nArg6))
        return 26;
    if (Byte(pArg1->n106) != Byte(nArg3))
    {
        if (Byte(pArg1->n106) == Byte(1))
            return 32;
        else if (Byte(pArg1->n106) == Byte(2))
            return 9;
        else if (Byte(pArg1->n106) == Byte(3))
            return 31;
        else
            return 33;
    }
    if (Byte(pArg1->n106) == Byte(1) && nArg5 >= 5)
        return 8;
    if (Byte(pArg1->n106) == Byte(2) && nArg5 >= 7)
        return 34;
    if (pArg1->n5668 & 0x800 && !(nArg2 & 4))
        return 12;
    if (pArg1->n5668 & 0x800 && nArg2 & 8)
        return 10;
    if (!(pArg1->n5668 & 0x800) && nArg2 & 4)
        return 11;
    if (pArg1->n5668 & 0x2000 && !sub_0000000140BE1340(nArg2, nArg3))
        return 14;
    if (pArg1->n5668 & 0x1000 && !sub_0000000140BE13D0(nArg2, nArg3))
        return 13;
    if (nArg2 & 0x80)
        return 28;
    return 0;
}
