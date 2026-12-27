#include <cstring>
#include <string.h>
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140A9F110
{

// MD5 over a buffer: init, update (0x140B51830), pad and finish, write the 16-byte digest.
struct HashState_140B51830
{
    unsigned long long nBits;        // +0x00
    unsigned int aState[4];          // +0x08
    unsigned int nBuffered;          // +0x18
    unsigned char aBlock[64];        // +0x1C
};

void sub_0000000140B515C0(HashState_140B51830* pState, const unsigned char* pBlock);   // 0x0000000140B515C0
void sub_0000000140B51830(HashState_140B51830* pState, const unsigned char* pData, unsigned long long nSize);   // 0x0000000140B51830

// 0x0000000140A9F110
static __declspec(noinline) void sub_0000000140A9F110(unsigned int* pDigest, const unsigned char* pData, unsigned long long nSize)
{
    HashState_140B51830 tState;
    tState.aState[0] = 0x67452301;
    tState.aState[1] = 0xEFCDAB89;
    tState.aState[2] = 0x98BADCFE;
    tState.aState[3] = 0x10325476;
    tState.nBuffered = 0;
    tState.nBits = 0;
    sub_0000000140B51830(&tState, pData, nSize);

    unsigned int nIndex = tState.nBuffered;
    tState.nBits += nIndex * 8;
    tState.aBlock[nIndex] = 0x80;
    ++tState.nBuffered;
    if (tState.nBuffered > 56)
    {
        while (tState.nBuffered < 64)
            tState.aBlock[tState.nBuffered++] = 0;
        sub_0000000140B515C0(&tState, tState.aBlock);
        tState.nBuffered = 0;
    }
    while (tState.nBuffered < 56)
        tState.aBlock[tState.nBuffered++] = 0;
    *(unsigned long long*)&tState.aBlock[56] = tState.nBits;
    sub_0000000140B515C0(&tState, tState.aBlock);
    pDigest[0] = tState.aState[0];
    pDigest[1] = tState.aState[1];
    pDigest[2] = tState.aState[2];
    pDigest[3] = tState.aState[3];
}

template<class A0, class A1, class A2> __forceinline void Call(A0&& a0, A1&& a1, A2&& a2)
{
    sub_0000000140A9F110((unsigned int*)a0, (const unsigned char*)a1, (unsigned long long)a2);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140B4BD10
{

extern const char g_00000001415C32E8[];   // 0x00000001415C32E8

// Writes bytes as lower-case hex text (an empty text when they do not fit) and returns the length that all of them need.
// 0x0000000140B4BD10
static __declspec(noinline) long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize)
{
    unsigned long long nNeeded = nSize * 2;
    if (szOut && nCapacity)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity - 1;
        long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || pEnd - pOut < 2)
                break;
            *pOut++ = g_00000001415C32E8[pSource[i] >> 4];
            *pOut++ = g_00000001415C32E8[pSource[i] & 0xF];
            ++i;
        }
        if (pOut != szOut + nNeeded)
            *szOut = 0;
        else
            *pOut = 0;
    }
    return nNeeded;
}

template<class A0, class A1, class A2, class A3> __forceinline long long Call(A0&& a0, A1&& a1, A2&& a2, A3&& a3)
{
    return sub_0000000140B4BD10((char*)a0, (unsigned long long)a1, (const unsigned char*)a2, (unsigned long long)a3);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140AB29D0
{

int sub_00000001400D05A0(void*,void*,const char*,...); // 0x00000001400D05A0
struct Callback_B2CA70{void*value;void(*function)(void*,void*,const char*);void*context;};
// Non-original callback prefix and fourth-slot float ABI inferred from the native XMM3 read. Third slot is unobserved.
// 0x0000000140AB29D0
static __declspec(noinline) void sub_0000000140AB29D0(Callback_B2CA70*p,const char*text,void*,float ratio){if(p->function){char buffer[512]="";char prefix[4]={'t','a','c','t'};*(int*)buffer=*(int*)prefix;buffer[4]='.';if(ratio<1.0f)sub_00000001400D05A0(buffer+5,(void*)507,"%s:%lld|c|@%0.2f\n",text,1ull,(double)ratio);else sub_00000001400D05A0(buffer+5,(void*)507,"%s:%lld|c\n",text,1ull);p->function(p->context,p->value,buffer);}}

template<class A0, class A1, class A2, class A3> __forceinline void Call(A0&& a0, A1&& a1, A2&& a2, A3&& a3)
{
    sub_0000000140AB29D0((Callback_B2CA70*)a0, (const char*)a1, (void*)a2, (float)a3);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x14354BF10) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1405030E0 {
struct Object_1405030E0;
struct Object_1405030E0_1;
struct Object_1405030E0
{
    unsigned char n00;                  // 0x00
};
struct Object_1405030E0_1
{
    unsigned char n00;                  // 0x00
};

static __forceinline void* sub_00000001405030E0(Object_1405030E0* pArg1, Object_1405030E0_1* pArg2)
{
    void* pLocal1 = pArg1->n00 < pArg2->n00 ? (void*)pArg1 : (void*)pArg2;
    return pLocal1;
}

}
namespace dbg_143532BF0 {
struct Callback_B2CA70;
static __forceinline void Ask_sub_0000000140AB29D0(Callback_B2CA70* a0, char const* a1, void* a2, float a3) { ::Known_140AB29D0::Call(a0, a1, a2, a3); }
static __forceinline void Call_sub_0000000140AB29D0(void* a0, int a1, void* a2, void* a3, float a4) { Ask_sub_0000000140AB29D0((Callback_B2CA70*)a0, (char const*)a2, (void*)a3, a4); }

static __forceinline void sub_0000000143532BF0(void* pArg1, void* pArg2, void* pArg3, float fArg4)
{
    Call_sub_0000000140AB29D0(pArg1, 0, pArg2, pArg3, fArg4);
}

}
namespace dbg_143534490 {
namespace cas {
static __forceinline long long Ask_sub_0000000140B4BD10(char* a0, unsigned long long a1, const unsigned char* a2, unsigned long long a3) { return (long long)::Known_140B4BD10::Call(a0, a1, a2, a3); }
}

static __forceinline void sub_0000000143534490(void* p0, void* p1, void* p2)
{
    cas::Ask_sub_0000000140B4BD10((char*)p0, (unsigned long long)p1, (const unsigned char*)p2, 16);
}

}
namespace dbg_143533E00 {
struct Object_143533B50;
struct Object_143533B50
{
    unsigned char n00;                      // 0x00
};

static __forceinline void* sub_0000000143534490(void* a0, void* a1, void* a2) { dbg_143534490::sub_0000000143534490((void*)a0, (void*)a1, (void*)a2); return (void*)0; }

static __forceinline void* sub_0000000143533E00(void* pArg1, void* pArg2, Object_143533B50* pArg3)
{
    return sub_0000000143534490(pArg1, pArg2, &pArg3->n00);
}

}
namespace dbg_14354D430 {
static __forceinline void* sub_0000000143533E00(void* a0, void* a1, void* a2) { return (void*)dbg_143533E00::sub_0000000143533E00((void*)a0, (void*)a1, (dbg_143533E00::Object_143533B50*)a2); }

static __forceinline void* sub_000000014354D430(void* pArg1, void* pArg2)
{
    return sub_0000000143533E00(pArg1, (void*)33, pArg2);
}

}
namespace dbg_14354D830 {
static __forceinline int sub_000000014354D830(int nArg1, int nArg2)
{
    return nArg1 & nArg2;
}

}
namespace dbg_140FB2D00 {
extern "C" int memcmp(const void*, const void*, unsigned long long);

static __forceinline bool sub_0000000140FB2D00(void* pArg1, void* pArg2, unsigned long long nArg3)
{
    return !memcmp(pArg1, pArg2, nArg3);
}

}
namespace dbg_14356B010 {
struct Object_14356B010;
struct Object_14356B010_1;
struct Object_14356B010_1
{
    unsigned char n00;                      // 0x00
};
struct Object_14356B010
{
    char _unk0x00[0x10];
};

static __forceinline void Ask_sub_0000000140A9F110(unsigned int* a0, unsigned char const* a1, unsigned long long a2) { ::Known_140A9F110::Call(a0, a1, a2); }
static __forceinline void Call_sub_0000000140A9F110(void* a0, void* a1, void* a2) { Ask_sub_0000000140A9F110((unsigned int*)a0, (unsigned char const*)a1, (unsigned long long)(unsigned long long)a2); }

static __forceinline void sub_000000014356B010(Object_14356B010_1* pArg1, void* pArg2, void* pArg3)
{
    Object_14356B010 tLocal1;
    Call_sub_0000000140A9F110(&tLocal1, pArg2, pArg3);
    memcpy(&pArg1->n00, (const void*)(&tLocal1), 16);
}

}
namespace dbg_14357FE00 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14357FE00;
struct Object_14357FE00_1;
struct Object_14357FE00_1
{
    unsigned char n00;                      // 0x00
};
struct Object_14357FE00
{
    char _unk0x00[0x10];
};

static __forceinline bool sub_0000000140FB2D00(void* a0, void* a1, void* a2) { return dbg_140FB2D00::sub_0000000140FB2D00((void*)a0, (void*)a1, (unsigned long long)(unsigned long long)a2); }
static __forceinline void sub_000000014356B010(void* a0, void* a1, void* a2) { dbg_14356B010::sub_000000014356B010((dbg_14356B010::Object_14356B010_1*)a0, (void*)a1, (void*)a2); }

static __forceinline bool sub_000000014357FE00(Object_14357FE00_1* pArg1, unsigned char nArg2, void* pArg3, int nArg4)
{
    BC_ASSERT_TEXT((unsigned long long)(unsigned int)nArg2 <= 16, "eKeySize <= sizeof(tactKey::data)");
    Object_14357FE00 tLocal1;
    sub_000000014356B010(&tLocal1, pArg3, (void*)(unsigned long long)(unsigned int)nArg4);
    return sub_0000000140FB2D00(&pArg1->n00, &tLocal1, (void*)(unsigned long long)(unsigned int)nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum class Byte : unsigned char {};
struct Object_14354BF10;
struct Object_14354BF10_1;
struct Object_14354BF10_2;
struct Object_14354BF10_3;
struct Object_14354BF10_4;
struct Object_14354BF10_5;
struct Object_14357FEA0_1;
struct Object_14357FEA0_2;
struct Object_14357FEA0_3;
struct Object_1435CB8C0;
struct Object_14354BF10_5
{
    char _unk0x00[0x28];
};
struct Object_14354BF10_4
{
    char _unk0x00[0x28];
};
struct Object_14354BF10_3
{
    char _unk0x00[0x28];
};
struct Object_14354BF10_2
{
    virtual void Slot0();
    virtual bool Slot1();
};
struct Object_14354BF10_1
{
    Object_14354BF10** p00;                 // 0x00
    unsigned char n08;                      // 0x08
    char _unk0x09[0xF];
    unsigned char n18;                      // 0x18
    char _unk0x19[0x7];
    void* p20;                              // 0x20
    int n28;                                // 0x28
    char _unk0x2C[0x4];
    Object_14357FEA0_1* p30;                // 0x30
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    unsigned int n44;                       // 0x44
    Object_1435CB8C0* p48;                  // 0x48
    unsigned char isSpanRead;               // 0x50
    char _unk0x51[0x3];
    int n54;                                // 0x54
    char _unk0x58[0x10];
    void* p68;                              // 0x68
    char _unk0x70[0x8];
    Object_1435CB8C0* p78;                  // 0x78
};
struct Object_14354BF10
{
    char _unk0x00[0x2A8];
    unsigned char n2A8;                     // 0x2A8
    char _unk0x2A9[0x5E7];
    unsigned char n890;                     // 0x890
    char _unk0x891[0x167];
    Object_14354BF10_2* p9F8;               // 0x9F8
    char _unk0xA00[0x8];
    void* pA08;                             // 0xA08
    char _unk0xA10[0xA0];
    void* pAB0;                             // 0xAB0
    void* pAB8;                             // 0xAB8
};

static __forceinline void* sub_00000001405030E0(void* a0, void* a1) { return (void*)dbg_1405030E0::sub_00000001405030E0((dbg_1405030E0::Object_1405030E0*)a0, (dbg_1405030E0::Object_1405030E0_1*)a1); }
static __forceinline void sub_0000000143532BF0(void* a0, void* a1, void* a2, float a3) { dbg_143532BF0::sub_0000000143532BF0((void*)a0, (void*)a1, (void*)a2, a3); }
static __forceinline void* sub_000000014354D430(void* a0, void* a1) { return (void*)dbg_14354D430::sub_000000014354D430((void*)a0, (void*)a1); }
static __forceinline int sub_000000014354D830(int a0, int a1) { return dbg_14354D830::sub_000000014354D830(a0, a1); }
static __forceinline bool sub_000000014357FE00(void* a0, unsigned char a1, void* a2, int a3) { return dbg_14357FE00::sub_000000014357FE00((dbg_14357FE00::Object_14357FE00_1*)a0, (unsigned char)a1, (void*)a2, a3); }
unsigned char sub_0000000140AC7580(long long, Object_14357FEA0_3*, void*, Object_14357FEA0_2*, Object_14357FEA0_1*, void*, unsigned char, void*, void*, unsigned char, void*, void*);   // 0x0000000140AC7580
unsigned char sub_0000000140AC70E0(void*, int, Object_1435CB8C0*, int, void*, char*, unsigned char, unsigned char, void*, void*, unsigned char, void*, void*, void*);   // 0x0000000140AC70E0
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140ABADE0
bool sub_0000000140ABADE0(Object_14354BF10_1* read)
{
    Object_14354BF10* pLocal1 = *read->p00;
    unsigned char nLocal2 = 0;
    bool bLocal3 = pLocal1->p9F8->Slot1();
    unsigned char nLocal4 = *(unsigned char*)sub_00000001405030E0(&read->n18, &bLocal3);
    unsigned char nLocal5 = sub_000000014354D830(read->n54, 1) == 1 ? true : false;
    unsigned char skipHashVerification = sub_000000014354D830(read->n54, 2) == 2 ? true : false;
    if (read->n28 == 1)
    {
        BC_ASSERT_TEXT(read->n40 == read->n38, "read->alignedCSpan.offset == read->alignedESpan.offset");
        BC_ASSERT_TEXT(read->n44 == read->n3C, "read->alignedCSpan.size == read->alignedESpan.size");
        BC_ASSERT(skipHashVerification || !read->isSpanRead);
        if (!skipHashVerification && !sub_000000014357FE00(&read->n08, nLocal4, read->p78, read->n3C))
        {
            nLocal2 = 8;
            Object_14354BF10_3 tLocal6;
            sub_000000014354D430(&tLocal6, &read->n08);
            if (0 != 1)
                LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\read_queue.cpp", 555, (char const*)"Unencoded data failed hash validation during file read. E-Key: %s", &tLocal6);
        }
        if (read->p78 != read->p48 && Byte(nLocal2) == Byte(0))
            memcpy(read->p48, (const void*)read->p78, read->n44);
    }
    else if (read->isSpanRead)
    {
        nLocal2 = sub_0000000140AC7580((long long)read->p48, (Object_14357FEA0_3*)(&read->n40), read->p78, (Object_14357FEA0_2*)(&read->n38), read->p30, read->p68, nLocal5, pLocal1->pAB0, pLocal1->pAB8, !skipHashVerification ? true : false, &pLocal1->n890, pLocal1->pA08);
        if (Byte(nLocal2) != Byte(0))
        {
            Object_14354BF10_4 tLocal7;
            sub_000000014354D430(&tLocal7, &read->n08);
            if (0 != 1)
                LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\read_queue.cpp", 585, (char const*)"Decode failed for span read. Span: { %u, %u }, E-Key: %s", read->n40, read->n44, &tLocal7);
        }
    }
    else
    {
        nLocal2 = sub_0000000140AC70E0(read->p48, read->n44, read->p78, read->n3C, &read->n08, (char*)read->p20, nLocal4, nLocal5, pLocal1->pAB0, pLocal1->pAB8, !skipHashVerification ? true : false, &pLocal1->n890, pLocal1->pA08, read->p68);
        if (Byte(nLocal2) != Byte(0))
        {
            Object_14354BF10_5 tLocal8;
            sub_000000014354D430(&tLocal8, &read->n08);
            if (0 != 1)
                LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\read_queue.cpp", 610, (char const*)"Decode failed for file read. E-Key: %s", &tLocal8);
        }
    }
    if (Byte(nLocal2) == Byte(8))
        sub_0000000143532BF0(&pLocal1->n2A8, (void*)"read_file.decode.corrupt", (void*)1, 1.0f);
    else if (Byte(nLocal2) != Byte(0))
        sub_0000000143532BF0(&pLocal1->n2A8, (void*)"read_file.decode.failure", (void*)1, 1.0f);
    return *(bool*)&nLocal2;
}
