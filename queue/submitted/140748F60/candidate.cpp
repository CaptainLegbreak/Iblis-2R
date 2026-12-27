// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140B4BC10
{

// iblis: std:c++17
__forceinline char ToLower(int c)
{
    return c >= 'A' && c - 'A' <= 'Z' - 'A' ? static_cast<char>(c + 32) : static_cast<char>(c);
}

// Compares two strings without regard to the case of A to Z; returns the difference of the first characters that differ.
// 0x0000000140B4BC10
static __declspec(noinline) int sub_0000000140B4BC10(const char* szFirst, const char* szSecond)
{
    int nFirst;
    int nSecond;
    do
    {
        nFirst = static_cast<unsigned char>(ToLower(*szFirst));
        szFirst++;
        nSecond = static_cast<unsigned char>(ToLower(*szSecond));
        szSecond++;
    } while (nFirst && nFirst == nSecond);
    return nFirst - nSecond;
}

template<class A0, class A1> __forceinline int Call(A0&& a0, A1&& a1)
{
    return sub_0000000140B4BC10((const char*)a0, (const char*)a1);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x14197E890) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14033DC20 {
static __forceinline long long sub_000000014033DC20(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140352C80 {
static __forceinline void* sub_0000000140352C80(void* pValue)
{
    return pValue;
}

}
namespace dbg_141980860 {
struct Object_140FAF800;
struct Object_140FAF800_1;
struct Object_140FAF800_2;
struct Object_140FAF800
{
    char _unk0x00[0x4];
    unsigned char n04;                  // 0x04
};
struct Object_140FAF800_1
{
    int n00;                            // 0x00
};
struct Object_140FAF800_2
{
    int n00;                            // 0x00
};

static __forceinline void* sub_0000000140352C80(void* a0) { return (void*)dbg_140352C80::sub_0000000140352C80((void*)a0); }

static __forceinline int sub_0000000141980860(Object_140FAF800* pArg1, void* pArg2)
{
    if (pArg1->n04)
    {
        Object_140FAF800_1* pLocal1 = (Object_140FAF800_1*)pArg1;
        return pLocal1->n00;
    }
    return ((Object_140FAF800_2*)sub_0000000140352C80(pArg2))->n00;
}

}
struct Object_14197E890;
struct Object_14197E890_1;
struct Object_14197E890_2;
struct Object_14197E890_2
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
    char _unk0x09[0x7];
    unsigned char n10;                      // 0x10
    char _unk0x11[0x16F];
    int n180;                               // 0x180
    unsigned char n184;                     // 0x184
};
struct Object_14197E890_1
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
    char _unk0x09[0x7];
    unsigned char n10;                      // 0x10
    char _unk0x11[0x16F];
    int n180;                               // 0x180
    unsigned char n184;                     // 0x184
};
struct Object_14197E890
{
    int n00;                                // 0x00
    int n04;                                // 0x04
};

static __forceinline void* sub_000000014033DC20(void* a0) { return (void*)(unsigned long long)dbg_14033DC20::sub_000000014033DC20((char*)a0); }
static __forceinline int sub_0000000141980860(void* a0, void* a1) { return dbg_141980860::sub_0000000141980860((dbg_141980860::Object_140FAF800*)a0, (void*)a1); }
static __forceinline int Ask_sub_0000000140B4BC10(char const* a0, char const* a1) { return (int)::Known_140B4BC10::Call(a0, a1); }
static __forceinline int Call_sub_0000000140B4BC10(void* a0, void* a1) { return (int)Ask_sub_0000000140B4BC10((char const*)a0, (char const*)a1); }

// 0x0000000140748F60
unsigned char sub_0000000140748F60(void* pArg1, Object_14197E890_1* pArg2, Object_14197E890_2* pArg3)
{
    Object_14197E890 tLocal1;
    tLocal1.n04 = 0x4F5349;
    void* pLocal2 = &pArg2->n184;
    int nLocal3 = 0;
    bool bLocal4 = sub_0000000141980860(pLocal2, &nLocal3) == 0x4F5349;
    void* pLocal5 = &pArg3->n184;
    tLocal1.n00 = 0;
    bool bLocal6 = sub_0000000141980860(pLocal5, &tLocal1) == 0x4F5349;
    if (bLocal4 || bLocal6)
    {
        if (bLocal4 && bLocal6)
        {
            int nLocal7 = pArg2->n180;
            int nLocal8 = pArg3->n180;
            void* pLocal9;
            void* pLocal10;
            return (unsigned char)(nLocal7 == nLocal8 ? (pLocal10 = sub_000000014033DC20(&pArg3->n10), (pLocal9 = sub_000000014033DC20(&pArg2->n10), Call_sub_0000000140B4BC10(pLocal9, pLocal10))) < 0 ? 1 : 0 : nLocal7 >= nLocal8 ? 1 : 0);
        }
        void* pLocal11;
        void* pLocal12;
        return (unsigned char)(bLocal4 == bLocal6 ? (pLocal12 = sub_000000014033DC20(&pArg3->n10), (pLocal11 = sub_000000014033DC20(&pArg2->n10), Call_sub_0000000140B4BC10(pLocal11, pLocal12))) < 0 ? 1 : 0 : bLocal4 >= bLocal6 ? 1 : 0);
    }
    int nLocal13 = pArg2->n08 && pArg2->n180 == 3 ? 1 : 0;
    int nLocal14 = pArg3->n08 && pArg3->n180 == 3 ? 1 : 0;
    if (nLocal13 == 0 && nLocal14 == 0)
    {
        int nLocal15 = pArg2->n180;
        int nLocal16 = pArg3->n180;
        void* pLocal17;
        void* pLocal18;
        return (unsigned char)(nLocal15 == nLocal16 ? (pLocal18 = sub_000000014033DC20(&pArg3->n10), (pLocal17 = sub_000000014033DC20(&pArg2->n10), Call_sub_0000000140B4BC10(pLocal17, pLocal18))) < 0 ? 1 : 0 : nLocal15 >= nLocal16 ? 1 : 0);
    }
    void* pLocal19;
    void* pLocal20;
    return (unsigned char)(nLocal13 == nLocal14 ? (pLocal20 = sub_000000014033DC20(&pArg3->n10), (pLocal19 = sub_000000014033DC20(&pArg2->n10), Call_sub_0000000140B4BC10(pLocal19, pLocal20))) < 0 ? 1 : 0 : nLocal13 >= nLocal14 ? 1 : 0);
}
