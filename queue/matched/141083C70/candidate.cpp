#include <emmintrin.h>
#include <intrin.h>
extern int g_0000000141D38140;   // 0x0000000141D38140

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_141083170
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
struct SharedPtr_141083170
{
    Shared_141083170* p;

    __forceinline SharedPtr_141083170() : p(nullptr) {}
    __forceinline ~SharedPtr_141083170()
    {
        if (p)
            p->Release();
    }
};

// Characters that need not end in a zero.
struct TextView_141083170
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};

struct Symbol_141083170
{
    void* p00;                              // 0x00
    int n08;                                // 0x08

    __forceinline Symbol_141083170() : p00(nullptr), n08(0) {}
};

// A function's name as the linker of the scripts writes it, and the symbol that belongs to it.
struct Mangled_141083170
{
    char szText[0x100];                     // 0x000
    SharedPtr_141083170 pLong;                      // 0x100: instead of the array when that is too small
    Symbol_141083170 tSymbol;                       // 0x108

    __forceinline Mangled_141083170() {}
};
bool sub_00000001407E3D30(Mangled_141083170* pOut, const TextView_141083170* pScope, const TextView_141083170* pName);   // 0x00000001407E3D30

// The two pieces of code of a built-in function: one that takes its arguments from the script's streams and calls the other.
struct Binding_141083170
{
    void* pUnpack;                          // 0x00
    void* pFunction;                        // 0x08
    int nIndex;                             // 0x10

    __forceinline void Set(void* pNewUnpack, void* pNewFunction)
    {
        pUnpack = pNewUnpack;
        pFunction = pNewFunction;
        nIndex = g_0000000141D38140;
    }
};
struct Definition_141083170
{
    void* p00;                              // 0x00: not used here
    Binding_141083170 tBinding;                     // 0x08
};
struct Table_1407E7620;
extern Table_1407E7620* g_0000000141DE7250;   // 0x0000000141DE7250
char sub_00000001407E3B20(Table_1407E7620* pTable, const Symbol_141083170* pSymbol, const Binding_141083170* pBinding);   // 0x00000001407E3B20

struct sub_0000000141022650_Args;
typedef void (*sub_0000000141022650_Fn)(void*, void*, void*, void*, int, void*);
void sub_0000000141022650(sub_0000000141022650_Args* pArgs, void* pUnused, sub_0000000141022650_Fn pfnCall);   // 0x0000000141022650
void sub_0000000141022650(void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(const void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(void*, void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(const void*, void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(void*, const void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(const void*, const void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(void*, void*, void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(void*, void*, const void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(void*, const void*, void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141022650(void*, const void*, const void*);   // 0x0000000141022650
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Source_141087230;
void* sub_0000000141086FF0(void* p1, Source_141087230* pSource, void* p3, void* p4, int nFlags, void* pExtra);   // 0x0000000141086FF0
void sub_0000000141087060();   // 0x0000000141087060
void sub_0000000141087060(void*);   // 0x0000000141087060
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001410870F0();   // 0x00000001410870F0
void sub_00000001410870F0(void*);   // 0x00000001410870F0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141087190();   // 0x0000000141087190
void sub_0000000141087190(void*);   // 0x0000000141087190
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_0000000141087230(void* p1, Source_141087230* pSource, void* p3, void* p4, int nFlags, void* pExtra);   // 0x0000000141087230
struct Source_1410872A0;
void* sub_00000001410872A0(void* p1, Source_1410872A0* pSource, void* p3, void* p4, int nFlags, void* pExtra);   // 0x00000001410872A0
void sub_0000000141087320();   // 0x0000000141087320
void sub_00000001410873C0();   // 0x00000001410873C0
void sub_0000000141087470();   // 0x0000000141087470
struct Shape_1410836C0;
int sub_00000001410836C0(void* p1, Shape_1410836C0* pShape, void* p3, void* p4, int n7, void* p8);   // 0x00000001410836C0
struct sub_00000001410170B0_Args;
typedef void (*sub_00000001410170B0_Function)(void*, void*, void*, void*, void*, void*, int, void*);
void sub_00000001410170B0(sub_00000001410170B0_Args* pArgs, void* pUnused, sub_00000001410170B0_Function pfnCall);   // 0x00000001410170B0
void sub_00000001410170B0(void*);   // 0x00000001410170B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001410170B0(const void*);   // 0x00000001410170B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001410170B0(void*, void*);   // 0x00000001410170B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001410170B0(const void*, void*);   // 0x00000001410170B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001410170B0(void*, const void*);   // 0x00000001410170B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001410170B0(const void*, const void*);   // 0x00000001410170B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001410170B0(void*, void*, void*);   // 0x00000001410170B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001410170B0(void*, void*, const void*);   // 0x00000001410170B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001410170B0(void*, const void*, void*);   // 0x00000001410170B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_00000001410170B0(void*, const void*, const void*);   // 0x00000001410170B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_0000000141087510(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141087510
void* sub_0000000141087550(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141087550
void* sub_0000000141087550(void*);   // 0x0000000141087550
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_0000000141087590(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141087590
void* sub_0000000141087590(void*);   // 0x0000000141087590
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_00000001410875D0(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x00000001410875D0
void* sub_00000001410875D0(void*);   // 0x00000001410875D0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_0000000141087610(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141087610
void* sub_0000000141087650(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141087650
void* sub_0000000141087690(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141087690
void* sub_00000001410876D0(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x00000001410876D0
void* sub_0000000141087710(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141087710
int sub_0000000141087750(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, int n7, void* p8);   // 0x0000000141087750
struct Obj;
typedef int (*Fn)(int, void*);
void sub_0000000141088190(Obj* o, void* unused, Fn fn, int* out);   // 0x0000000141088190
void sub_0000000141083930();   // 0x0000000141083930
struct Obj141088180;
void sub_0000000141088180(Obj141088180* pThis, void* p2, void (*pfnCallback)(void* p1, int n2, void* p3));   // 0x0000000141088180
void sub_0000000141088180(void*);   // 0x0000000141088180
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141088180(const void*);   // 0x0000000141088180
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141088180(void*, void*);   // 0x0000000141088180
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141088180(const void*, void*);   // 0x0000000141088180
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141088180(void*, const void*);   // 0x0000000141088180
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141088180(const void*, const void*);   // 0x0000000141088180
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141088180(void*, void*, void*);   // 0x0000000141088180
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141088180(void*, void*, const void*);   // 0x0000000141088180
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141088180(void*, const void*, void*);   // 0x0000000141088180
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141088180(void*, const void*, const void*);   // 0x0000000141088180
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Output_1410877A0;
struct Mesh_1410877A0;
void sub_00000001410877A0(Output_1410877A0& tOut, unsigned int nChannel, const Mesh_1410877A0& tMesh);   // 0x00000001410877A0
void sub_0000000141087900(void* pThis, void* a, void* b);   // 0x0000000141087900
void sub_0000000141087930(void* pThis, void* a, void* b);   // 0x0000000141087930
struct Buffer_141087960;
void sub_0000000141087960(Buffer_141087960* pBuffer, void* pArg1, void* pArg2);   // 0x0000000141087960
struct Output_1410879E0;
struct Mesh_1410879E0;
void sub_00000001410879E0(Output_1410879E0& tOut, unsigned int nChannel, const Mesh_1410879E0& tMesh);   // 0x00000001410879E0
void sub_0000000141087B40(void* pThis, void* a, void* b);   // 0x0000000141087B40
void sub_0000000141087B70(void* pThis, void* a, void* b);   // 0x0000000141087B70
struct Buffer_141087BA0;
void sub_0000000141087BA0(Buffer_141087BA0* pBuffer, void* pArg1, void* pArg2);   // 0x0000000141087BA0
struct Output_141087C20;
struct Mesh_141087C20;
void sub_0000000141087C20(Output_141087C20& tOut, unsigned int nChannel, const Mesh_141087C20& tMesh);   // 0x0000000141087C20
struct Output_141087D80;
struct Mesh_141087D80;
void sub_0000000141087D80(Output_141087D80& tOut, unsigned int nChannel, const Mesh_141087D80& tMesh);   // 0x0000000141087D80
struct Span_14100D120;
struct Mesh_141087F00;
void sub_0000000141087F00(Span_14100D120* pOut, unsigned int nIndex, Mesh_141087F00* pMesh);   // 0x0000000141087F00
void sub_0000000141088010();   // 0x0000000141088010
void sub_0000000141083770();   // 0x0000000141083770
struct Request;
typedef int (*Handler)(void* pContext, unsigned int nType, unsigned int nSize, void* pData, void* pUser);
int sub_0000000141088150(Request* pRequest, void* pUnused, Handler pfnHandler);   // 0x0000000141088150
void sub_00000001410839C0();   // 0x00000001410839C0
struct Call_141088120;
typedef void (*Handler_141088120)(void* pContext, int nCode, void* pData, int nSize, void* pUser, void* pResult);
void sub_0000000141088120(Call_141088120* pCall, void* pUnused, Handler_141088120 pHandler);   // 0x0000000141088120
void sub_0000000141083B40();   // 0x0000000141083B40

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 42 built-in functions. False when any could not be added.
// 0x0000000141083C70
bool sub_0000000141083C70()
{
    Definition_141083170 tDefinition;
    tDefinition.tBinding.Set((void*)(void (*)(sub_0000000141022650_Args*, void*, sub_0000000141022650_Fn))&sub_0000000141022650, (void*)&sub_0000000141086FF0);
    const bool bFirst = Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_bool_bool_int_pCtxS", 44 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000141022650, (void*)(void (*)())&sub_0000000141087060);
    bool bLinked = Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_bool2_bool2_int_pCtxS", 46 }, tDefinition.tBinding);
    bLinked &= bFirst;
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000141022650, (void*)(void (*)())&sub_00000001410870F0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_bool3_bool3_int_pCtxS", 46 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000141022650, (void*)(void (*)())&sub_0000000141087190);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_bool4_bool4_int_pCtxS", 46 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000141022650, (void*)&sub_0000000141087230);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_int_int_int_pCtxS", 42 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000141022650, (void*)(void (*)(void*))&sub_0000000141087060);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_int2_int2_int_pCtxS", 44 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000141022650, (void*)(void (*)(void*))&sub_00000001410870F0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_int3_int3_int_pCtxS", 44 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000141022650, (void*)(void (*)(void*))&sub_0000000141087190);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_int4_int4_int_pCtxS", 44 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, const void*))&sub_0000000141022650, (void*)&sub_00000001410872A0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_float_float_int_pCtxS", 46 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, void*))&sub_0000000141022650, (void*)&sub_0000000141087320);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_float2_float2_int_pCtxS", 48 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, const void*))&sub_0000000141022650, (void*)&sub_00000001410873C0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_float3_float3_int_pCtxS", 48 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, void*))&sub_0000000141022650, (void*)&sub_0000000141087470);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_float4_float4_int_pCtxS", 48 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, const void*))&sub_0000000141022650, (void*)&sub_00000001410836C0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElement_int3_orientation_orientation_int_pCtxS", 58 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(sub_00000001410170B0_Args*, void*, sub_00000001410170B0_Function))&sub_00000001410170B0, (void*)&sub_0000000141087510);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_bool_bool_bool_bool_int_pCtxS", 55 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_00000001410170B0, (void*)(void* (*)(void*, void*, void*, void*, void*, void*, int, void*))&sub_0000000141087550);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_bool2_bool2_bool2_bool2_int_pCtxS", 59 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_00000001410170B0, (void*)(void* (*)(void*, void*, void*, void*, void*, void*, int, void*))&sub_0000000141087590);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_bool3_bool3_bool3_bool3_int_pCtxS", 59 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_00000001410170B0, (void*)(void* (*)(void*, void*, void*, void*, void*, void*, int, void*))&sub_00000001410875D0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_bool4_bool4_bool4_bool4_int_pCtxS", 59 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_00000001410170B0, (void*)&sub_0000000141087610);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_int_int_int_int_int_pCtxS", 51 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_00000001410170B0, (void*)(void* (*)(void*))&sub_0000000141087550);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_int2_int2_int2_int2_int_pCtxS", 55 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_00000001410170B0, (void*)(void* (*)(void*))&sub_0000000141087590);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_int3_int3_int3_int3_int_pCtxS", 55 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_00000001410170B0, (void*)(void* (*)(void*))&sub_00000001410875D0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_int4_int4_int4_int4_int_pCtxS", 55 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, const void*))&sub_00000001410170B0, (void*)&sub_0000000141087650);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_float_float_float_float_int_pCtxS", 59 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, void*))&sub_00000001410170B0, (void*)&sub_0000000141087690);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_float2_float2_float2_float2_int_pCtxS", 63 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, const void*))&sub_00000001410170B0, (void*)&sub_00000001410876D0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_float3_float3_float3_float3_int_pCtxS", 63 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, void*))&sub_00000001410170B0, (void*)&sub_0000000141087710);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_float4_float4_float4_float4_int_pCtxS", 63 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, const void*))&sub_00000001410170B0, (void*)&sub_0000000141087750);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "buildPayloadElementD_int3_orientation_orientation_orientation_orientation_int_pCtxS", 83 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000141088190, (void*)&sub_0000000141083930);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "hasPayloadElement_int_pCtxN", 27 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(Obj141088180*, void*, void (*)(void* p1, int n2, void* p3)))&sub_0000000141088180, (void*)&sub_00000001410877A0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementB1_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000141088180, (void*)&sub_0000000141087900);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementB2_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000141088180, (void*)&sub_0000000141087930);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementB3_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000141088180, (void*)&sub_0000000141087960);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementB4_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000141088180, (void*)&sub_00000001410879E0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementI1_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000141088180, (void*)&sub_0000000141087B40);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementI2_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000141088180, (void*)&sub_0000000141087B70);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementI3_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000141088180, (void*)&sub_0000000141087BA0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementI4_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, const void*))&sub_0000000141088180, (void*)&sub_0000000141087C20);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementF1_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, void*))&sub_0000000141088180, (void*)&sub_0000000141087D80);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementF2_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, const void*))&sub_0000000141088180, (void*)&sub_0000000141087F00);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementF3_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, void*))&sub_0000000141088180, (void*)&sub_0000000141088010);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementF4_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, const void*))&sub_0000000141088180, (void*)&sub_0000000141083770);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "extractPayloadElementO_int_pCtxS", 32 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000141088150, (void*)&sub_00000001410839C0);
    bLinked &= Link(TextView_141083170{ "particleEvent", 13 }, TextView_141083170{ "initPayload_int_int3_pCtxS", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000141088120, (void*)&sub_0000000141083B40);
    tDefinition.tBinding.nIndex = 0;
    bLinked &= Link(TextView_141083170{ "particleEvent", 13 }, TextView_141083170{ "appendPayload_int_int_int_pCtxS", 31 }, tDefinition.tBinding);
    return bLinked;
}
