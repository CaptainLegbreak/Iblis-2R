// The Debug build's source for this function (Iblis-2R-Debug 0x1435CCBE0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1435CD6C0 {
static __forceinline int sub_00000001435CD6C0(unsigned int nArg1)
{
    return nArg1 <= 256 ? 8 : nArg1 <= 512 ? 9 : nArg1 <= 0x400 ? 10 : nArg1 <= 0x800 ? 11 : nArg1 <= 0x1000 ? 12 : nArg1 <= 0x2000 ? 13 : nArg1 <= 0x4000 ? 14 : 15;
}

}
namespace dbg_1435CDE90 {
static __forceinline void* sub_00000001435CDE90(void* pValue)
{
    return pValue;
}

}
namespace dbg_1435CDF30 {
static __forceinline void* sub_00000001435CDF30(void* pValue)
{
    return pValue;
}

}
namespace dbg_1435CDFF0 {
struct Object_140355080;
struct Object_140355080_1;
struct Object_140355080_2;
struct Object_140355080_1
{
    char _unk0x00[0x8];
};
struct Object_140355080_2
{
    Object_140355080_1 t00;                 // 0x00
};
struct Object_140355080
{
    Object_140355080_1 t00;                 // 0x00
    unsigned char n08;                      // 0x08
};

static __forceinline void* sub_00000001435CDF30(void* a0) { return (void*)dbg_1435CDF30::sub_00000001435CDF30((void*)a0); }

static __forceinline void* sub_00000001435CDFF0(Object_140355080* pArg1, void* pArg2)
{
    pArg1->t00 = ((Object_140355080_2*)sub_00000001435CDF30(pArg2))->t00;
    pArg1->n08 = 1;
    return pArg1;
}

}
namespace dbg_1435CDEE0 {
static __forceinline void* sub_00000001435CDE90(void* a0) { return (void*)dbg_1435CDE90::sub_00000001435CDE90((void*)a0); }
static __forceinline void* sub_00000001435CDFF0(void* a0, void* a1) { return (void*)dbg_1435CDFF0::sub_00000001435CDFF0((dbg_1435CDFF0::Object_140355080*)a0, (void*)a1); }

static __forceinline void* sub_00000001435CDEE0(void* pArg1, void* pArg2)
{
    sub_00000001435CDFF0(pArg1, sub_00000001435CDE90(pArg2));
    return pArg1;
}

}
namespace dbg_1435CDF70 {
struct D2Record140B65730Strc
{
    void* pValue;                       // 0x00
};

static __forceinline D2Record140B65730Strc* sub_00000001435CDF70(D2Record140B65730Strc* pRecord, void* pValue)
{
    pRecord->pValue = pValue;
    return pRecord;
}

}
namespace dbg_1435CE340 {
struct sub_00000001435CE340_Object
{
    void* pValue;                                    // +0x00
};

struct Stream_140B5FE60;
int sub_0000000140B5FE60(Stream_140B5FE60*);   // 0x0000000140B5FE60
static __forceinline void Call_sub_0000000140B5FE60(void* a0) { sub_0000000140B5FE60((Stream_140B5FE60*)a0); }

static __forceinline void sub_00000001435CE340(sub_00000001435CE340_Object* pObject)
{
    Call_sub_0000000140B5FE60(pObject->pValue);
}

}
namespace dbg_1435CE080 {
struct Object_140356580;
struct Object_140356580
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x7];
    unsigned char n08;                      // 0x08
};

static __forceinline void sub_00000001435CE340(void* a0) { dbg_1435CE340::sub_00000001435CE340((dbg_1435CE340::sub_00000001435CE340_Object*)a0); }

static __forceinline void sub_00000001435CE080(Object_140356580* pArg1)
{
    if (pArg1->n08 != 0)
        sub_00000001435CE340(&pArg1->n00);
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum class Byte : unsigned char {};
struct Object_1435CCBE0;
struct Object_1435CCBE0_1;
struct Object_1435CCBE0_2;
struct Object_1435CCBE0_2
{
    void* _unk0x00[2];
};
struct Object_1435CCBE0_1
{
    void* _unk0x00[2];
};
struct Object_1435CCBE0
{
    void* p00;                              // 0x00
    unsigned int n08;                       // 0x08
    int n0C;                                // 0x0C
    long long n10;                          // 0x10
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    void* p20;                              // 0x20
    void* _unk0x28[7];
};

static __forceinline int sub_00000001435CD6C0(unsigned int a0) { return dbg_1435CD6C0::sub_00000001435CD6C0((unsigned int)a0); }
struct z_stream_140AD80F0;
int sub_0000000140AD80F0(z_stream_140AD80F0*, int, unsigned int);   // 0x0000000140AD80F0
static __forceinline unsigned char Call_sub_0000000140AD80F0(void* a0, int a1, int a2) { return (unsigned char)sub_0000000140AD80F0((z_stream_140AD80F0*)a0, a1, (unsigned int)a2); }
static __forceinline void* sub_00000001435CDEE0(void* a0, void* a1) { return (void*)dbg_1435CDEE0::sub_00000001435CDEE0((void*)a0, (void*)a1); }
static __forceinline void* sub_00000001435CDF70(void* a0, void* a1) { return (void*)dbg_1435CDF70::sub_00000001435CDF70((dbg_1435CDF70::D2Record140B65730Strc*)a0, (void*)a1); }
static __forceinline bool sub_00000001435CE080(void* a0) { dbg_1435CE080::sub_00000001435CE080((dbg_1435CE080::Object_140356580*)a0); return (bool)0; }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))
int sub_0000000140B5F4D0(void*, int);   // 0x0000000140B5F4D0

struct DeflateGuard : Object_1435CCBE0_2 { __forceinline ~DeflateGuard() { sub_00000001435CE080(this); } };
// 0x0000000140AD8490
unsigned char sub_0000000140AD8490(unsigned char* pArg1, unsigned int nArg2, void* pArg3, unsigned int nArg4, int nArg5, int nArg6, unsigned char nArg7, int* pArg8, bool nArg9)
{
    if (nArg2 < 2)
        return 4;
    int nLocal1 = nArg7 ? sub_00000001435CD6C0(nArg4) : nArg6;
    Object_1435CCBE0 tLocal2;
    int bLocal3 = Call_sub_0000000140AD80F0(&tLocal2, nArg5, nLocal1);
    if (Byte(bLocal3) != Byte(0))
        return bLocal3;
    Object_1435CCBE0_1 tLocal4;
    DeflateGuard tLocal5;
    sub_00000001435CDEE0(&tLocal5, sub_00000001435CDF70(&tLocal4, &tLocal2));
    unsigned char* pLocal6 = pArg1;
    if (nArg9)
        pLocal6[0] = 90;
    unsigned int nLocal7 = nArg9 ? 1 : 0;
    void* pLocal8 = pArg3;
    BC_ASSERT_TEXT(tLocal2.n0C == 0 && tLocal2.n1C == 0, "stream.total_in == 0 && stream.total_out == 0");
    tLocal2.p00 = pLocal8;
    tLocal2.n08 = nArg4;
    tLocal2.n10 = (long long)pLocal6 + (unsigned long long)nLocal7;
    tLocal2.n18 = nArg2 - nLocal7;
    int nLocal9 = sub_0000000140B5F4D0(&tLocal2, 4);
    if (nLocal9 == 1)
    {
        BC_ASSERT_TEXT(tLocal2.n08 == 0 && tLocal2.n0C == nArg4, "stream.avail_in == 0 && stream.total_in == srcLen");
        BC_ASSERT_TEXT(tLocal2.n1C == nArg2 - nLocal7 - tLocal2.n18, "stream.total_out == (dstLen - headerSize) - stream.avail_out");
        *pArg8 = tLocal2.n1C + nLocal7;
        unsigned char nLocal10 = 0;

        return nLocal10;
    }
    if (nLocal9 == -2)
    {
        void* pLocal11 = tLocal2.p20 ? tLocal2.p20 : (void*)"error";
        if (0 != 1)
            LogRelease((char const*)"tact", 3, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\codec\\codec_zlib.cpp", 190, (char const*)"Potential memory stomp detected during encoding. Error (%d): %s", nLocal9, pLocal11);
    }
    if (nLocal9 != 0)
    {
        void* pLocal12 = tLocal2.p20 ? tLocal2.p20 : (void*)"error";
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\codec\\codec_zlib.cpp", 197, (char const*)"Zlib deflate failed. Error (%d): %s", nLocal9, pLocal12);
    }
    unsigned char nLocal13;
    unsigned char nLocal14;
    switch (nLocal9)
    {
    case 0:
        BC_ASSERT_TEXT(tLocal2.n18 == 0, "stream.avail_out == 0");
        nLocal14 = 4;
        
        return nLocal14;
    case -5:
        if (tLocal2.n18 == 0 && tLocal2.n08 > 0)
        {
            unsigned char nLocal15 = 4;
            
            return nLocal15;
        }
        else
        {
            unsigned char nLocal16 = 3;

            return nLocal16;
        }
    case -4:
        nLocal13 = 1;
        
        return nLocal13;
    }
    unsigned char nLocal17 = 1;
    
    return nLocal17;

}
