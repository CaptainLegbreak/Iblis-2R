#include <emmintrin.h>
#include <intrin.h>
extern int g_0000000141C48F60;   // 0x0000000141C48F60

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140FFEEA0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
struct SharedPtr_140FFEEA0
{
    Shared_140FFEEA0* p;

    __forceinline SharedPtr_140FFEEA0() : p(nullptr) {}
    __forceinline ~SharedPtr_140FFEEA0()
    {
        if (p)
            p->Release();
    }
};

// Characters that need not end in a zero.
struct TextView_140FFEEA0
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08
};

struct Symbol_140FFEEA0
{
    void* p00;                              // 0x00
    int n08;                                // 0x08

    __forceinline Symbol_140FFEEA0() : p00(nullptr), n08(0) {}
};

// A function's name as the linker of the scripts writes it, and the symbol that belongs to it.
struct Mangled_140FFEEA0
{
    char szText[0x100];                     // 0x000
    SharedPtr_140FFEEA0 pLong;                      // 0x100: instead of the array when that is too small
    Symbol_140FFEEA0 tSymbol;                       // 0x108

    __forceinline Mangled_140FFEEA0() {}
};
bool sub_0000000140772C10(Mangled_140FFEEA0* pOut, const TextView_140FFEEA0* pScope, const TextView_140FFEEA0* pName);   // 0x0000000140772C10

// The two pieces of code of a built-in function: one that takes its arguments from the script's streams and calls the other.
struct Binding_140FFEEA0
{
    void* pUnpack;                          // 0x00
    void* pFunction;                        // 0x08
    int nIndex;                             // 0x10

    __forceinline void Set(void* pNewUnpack, void* pNewFunction)
    {
        pUnpack = pNewUnpack;
        pFunction = pNewFunction;
        nIndex = g_0000000141C48F60;
    }
};
struct Definition_140FFEEA0
{
    void* p00;                              // 0x00: not used here
    Binding_140FFEEA0 tBinding;                     // 0x08
};
struct Table_140776500;
extern Table_140776500* g_0000000141CF8038;   // 0x0000000141CF8038
char sub_0000000140772A00(Table_140776500* pTable, const Symbol_140FFEEA0* pSymbol, const Binding_140FFEEA0* pBinding);   // 0x0000000140772A00

struct sub_0000000140F9E380_Args;
typedef void (*sub_0000000140F9E380_Fn)(void*, void*, void*, void*, int, void*);
void sub_0000000140F9E380(sub_0000000140F9E380_Args* pArgs, void* pUnused, sub_0000000140F9E380_Fn pfnCall);   // 0x0000000140F9E380
void sub_0000000140F9E380(void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(const void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(void*, void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(const void*, void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(void*, const void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(const void*, const void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(void*, void*, void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(void*, void*, const void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(void*, const void*, void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F9E380(void*, const void*, const void*);   // 0x0000000140F9E380
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Source_141002F60;
void* sub_0000000141002D20(void* p1, Source_141002F60* pSource, void* p3, void* p4, int nFlags, void* pExtra);   // 0x0000000141002D20
void sub_0000000141002D90();   // 0x0000000141002D90
void sub_0000000141002D90(void*);   // 0x0000000141002D90
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141002E20();   // 0x0000000141002E20
void sub_0000000141002E20(void*);   // 0x0000000141002E20
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141002EC0();   // 0x0000000141002EC0
void sub_0000000141002EC0(void*);   // 0x0000000141002EC0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_0000000141002F60(void* p1, Source_141002F60* pSource, void* p3, void* p4, int nFlags, void* pExtra);   // 0x0000000141002F60
struct Source_141002FD0;
void* sub_0000000141002FD0(void* p1, Source_141002FD0* pSource, void* p3, void* p4, int nFlags, void* pExtra);   // 0x0000000141002FD0
void sub_0000000141003050();   // 0x0000000141003050
void sub_00000001410030F0();   // 0x00000001410030F0
void sub_00000001410031A0();   // 0x00000001410031A0
struct Shape_140FFF3F0;
int sub_0000000140FFF3F0(void* p1, Shape_140FFF3F0* pShape, void* p3, void* p4, int n7, void* p8);   // 0x0000000140FFF3F0
struct sub_0000000140F92DE0_Args;
typedef void (*sub_0000000140F92DE0_Function)(void*, void*, void*, void*, void*, void*, int, void*);
void sub_0000000140F92DE0(sub_0000000140F92DE0_Args* pArgs, void* pUnused, sub_0000000140F92DE0_Function pfnCall);   // 0x0000000140F92DE0
void sub_0000000140F92DE0(void*);   // 0x0000000140F92DE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F92DE0(const void*);   // 0x0000000140F92DE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F92DE0(void*, void*);   // 0x0000000140F92DE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F92DE0(const void*, void*);   // 0x0000000140F92DE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F92DE0(void*, const void*);   // 0x0000000140F92DE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F92DE0(const void*, const void*);   // 0x0000000140F92DE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F92DE0(void*, void*, void*);   // 0x0000000140F92DE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F92DE0(void*, void*, const void*);   // 0x0000000140F92DE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F92DE0(void*, const void*, void*);   // 0x0000000140F92DE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140F92DE0(void*, const void*, const void*);   // 0x0000000140F92DE0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_0000000141003240(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141003240
void* sub_0000000141003280(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141003280
void* sub_0000000141003280(void*);   // 0x0000000141003280
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_00000001410032C0(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x00000001410032C0
void* sub_00000001410032C0(void*);   // 0x00000001410032C0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_0000000141003300(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141003300
void* sub_0000000141003300(void*);   // 0x0000000141003300
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_0000000141003340(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141003340
void* sub_0000000141003380(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141003380
void* sub_00000001410033C0(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x00000001410033C0
void* sub_0000000141003400(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141003400
void* sub_0000000141003440(void* pA, void* pB, void* pC, void* pD, void* pE, void* pF, int nG, void* pI);   // 0x0000000141003440
int sub_0000000141003480(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, int n7, void* p8);   // 0x0000000141003480
struct Obj;
typedef int (*Fn)(int, void*);
void sub_0000000141003EC0(Obj* o, void* unused, Fn fn, int* out);   // 0x0000000141003EC0
void sub_0000000140FFF660();   // 0x0000000140FFF660
struct Obj141003EB0;
void sub_0000000141003EB0(Obj141003EB0* pThis, void* p2, void (*pfnCallback)(void* p1, int n2, void* p3));   // 0x0000000141003EB0
void sub_0000000141003EB0(void*);   // 0x0000000141003EB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141003EB0(const void*);   // 0x0000000141003EB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141003EB0(void*, void*);   // 0x0000000141003EB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141003EB0(const void*, void*);   // 0x0000000141003EB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141003EB0(void*, const void*);   // 0x0000000141003EB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141003EB0(const void*, const void*);   // 0x0000000141003EB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141003EB0(void*, void*, void*);   // 0x0000000141003EB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141003EB0(void*, void*, const void*);   // 0x0000000141003EB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141003EB0(void*, const void*, void*);   // 0x0000000141003EB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000141003EB0(void*, const void*, const void*);   // 0x0000000141003EB0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Output_1410034D0;
struct Mesh_1410034D0;
void sub_00000001410034D0(Output_1410034D0& tOut, unsigned int nChannel, const Mesh_1410034D0& tMesh);   // 0x00000001410034D0
void sub_0000000141003630(void* pThis, void* a, void* b);   // 0x0000000141003630
void sub_0000000141003660(void* pThis, void* a, void* b);   // 0x0000000141003660
struct Buffer_141003690;
void sub_0000000141003690(Buffer_141003690* pBuffer, void* pArg1, void* pArg2);   // 0x0000000141003690
struct Output_141003710;
struct Mesh_141003710;
void sub_0000000141003710(Output_141003710& tOut, unsigned int nChannel, const Mesh_141003710& tMesh);   // 0x0000000141003710
void sub_0000000141003870(void* pThis, void* a, void* b);   // 0x0000000141003870
void sub_00000001410038A0(void* pThis, void* a, void* b);   // 0x00000001410038A0
struct Buffer_1410038D0;
void sub_00000001410038D0(Buffer_1410038D0* pBuffer, void* pArg1, void* pArg2);   // 0x00000001410038D0
struct Output_141003950;
struct Mesh_141003950;
void sub_0000000141003950(Output_141003950& tOut, unsigned int nChannel, const Mesh_141003950& tMesh);   // 0x0000000141003950
struct Output_141003AB0;
struct Mesh_141003AB0;
void sub_0000000141003AB0(Output_141003AB0& tOut, unsigned int nChannel, const Mesh_141003AB0& tMesh);   // 0x0000000141003AB0
struct Span_140F88E50;
struct Mesh_141003C30;
void sub_0000000141003C30(Span_140F88E50* pOut, unsigned int nIndex, Mesh_141003C30* pMesh);   // 0x0000000141003C30
void sub_0000000141003D40();   // 0x0000000141003D40
void sub_0000000140FFF4A0();   // 0x0000000140FFF4A0
struct Request;
typedef int (*Handler)(void* pContext, unsigned int nType, unsigned int nSize, void* pData, void* pUser);
int sub_0000000141003E80(Request* pRequest, void* pUnused, Handler pfnHandler);   // 0x0000000141003E80
void sub_0000000140FFF6F0();   // 0x0000000140FFF6F0
struct Call_141003E50;
typedef void (*Handler_141003E50)(void* pContext, int nCode, void* pData, int nSize, void* pUser, void* pResult);
void sub_0000000141003E50(Call_141003E50* pCall, void* pUnused, Handler_141003E50 pHandler);   // 0x0000000141003E50
void sub_0000000140FFF870();   // 0x0000000140FFF870

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 42 built-in functions. False when any could not be added.
// 0x0000000140FFF9A0
bool sub_0000000140FFF9A0()
{
    Definition_140FFEEA0 tDefinition;
    tDefinition.tBinding.Set((void*)(void (*)(sub_0000000140F9E380_Args*, void*, sub_0000000140F9E380_Fn))&sub_0000000140F9E380, (void*)&sub_0000000141002D20);
    const bool bFirst = Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_bool_bool_int_pCtxS", 44 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140F9E380, (void*)(void (*)())&sub_0000000141002D90);
    bool bLinked = Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_bool2_bool2_int_pCtxS", 46 }, tDefinition.tBinding);
    bLinked &= bFirst;
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000140F9E380, (void*)(void (*)())&sub_0000000141002E20);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_bool3_bool3_int_pCtxS", 46 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140F9E380, (void*)(void (*)())&sub_0000000141002EC0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_bool4_bool4_int_pCtxS", 46 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000140F9E380, (void*)&sub_0000000141002F60);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_int_int_int_pCtxS", 42 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140F9E380, (void*)(void (*)(void*))&sub_0000000141002D90);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_int2_int2_int_pCtxS", 44 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140F9E380, (void*)(void (*)(void*))&sub_0000000141002E20);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_int3_int3_int_pCtxS", 44 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140F9E380, (void*)(void (*)(void*))&sub_0000000141002EC0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_int4_int4_int_pCtxS", 44 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, const void*))&sub_0000000140F9E380, (void*)&sub_0000000141002FD0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_float_float_int_pCtxS", 46 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, void*))&sub_0000000140F9E380, (void*)&sub_0000000141003050);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_float2_float2_int_pCtxS", 48 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, const void*))&sub_0000000140F9E380, (void*)&sub_00000001410030F0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_float3_float3_int_pCtxS", 48 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, void*))&sub_0000000140F9E380, (void*)&sub_00000001410031A0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_float4_float4_int_pCtxS", 48 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, const void*))&sub_0000000140F9E380, (void*)&sub_0000000140FFF3F0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElement_int3_orientation_orientation_int_pCtxS", 58 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(sub_0000000140F92DE0_Args*, void*, sub_0000000140F92DE0_Function))&sub_0000000140F92DE0, (void*)&sub_0000000141003240);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_bool_bool_bool_bool_int_pCtxS", 55 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140F92DE0, (void*)(void* (*)(void*, void*, void*, void*, void*, void*, int, void*))&sub_0000000141003280);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_bool2_bool2_bool2_bool2_int_pCtxS", 59 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000140F92DE0, (void*)(void* (*)(void*, void*, void*, void*, void*, void*, int, void*))&sub_00000001410032C0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_bool3_bool3_bool3_bool3_int_pCtxS", 59 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140F92DE0, (void*)(void* (*)(void*, void*, void*, void*, void*, void*, int, void*))&sub_0000000141003300);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_bool4_bool4_bool4_bool4_int_pCtxS", 59 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000140F92DE0, (void*)&sub_0000000141003340);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_int_int_int_int_int_pCtxS", 51 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140F92DE0, (void*)(void* (*)(void*))&sub_0000000141003280);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_int2_int2_int2_int2_int_pCtxS", 55 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140F92DE0, (void*)(void* (*)(void*))&sub_00000001410032C0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_int3_int3_int3_int3_int_pCtxS", 55 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140F92DE0, (void*)(void* (*)(void*))&sub_0000000141003300);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_int4_int4_int4_int4_int_pCtxS", 55 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, const void*))&sub_0000000140F92DE0, (void*)&sub_0000000141003380);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_float_float_float_float_int_pCtxS", 59 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, void*))&sub_0000000140F92DE0, (void*)&sub_00000001410033C0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_float2_float2_float2_float2_int_pCtxS", 63 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, const void*))&sub_0000000140F92DE0, (void*)&sub_0000000141003400);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_float3_float3_float3_float3_int_pCtxS", 63 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, void*))&sub_0000000140F92DE0, (void*)&sub_0000000141003440);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_float4_float4_float4_float4_int_pCtxS", 63 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, const void*))&sub_0000000140F92DE0, (void*)&sub_0000000141003480);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "buildPayloadElementD_int3_orientation_orientation_orientation_orientation_int_pCtxS", 83 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000141003EC0, (void*)&sub_0000000140FFF660);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "hasPayloadElement_int_pCtxN", 27 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(Obj141003EB0*, void*, void (*)(void* p1, int n2, void* p3)))&sub_0000000141003EB0, (void*)&sub_00000001410034D0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementB1_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000141003EB0, (void*)&sub_0000000141003630);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementB2_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000141003EB0, (void*)&sub_0000000141003660);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementB3_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000141003EB0, (void*)&sub_0000000141003690);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementB4_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000141003EB0, (void*)&sub_0000000141003710);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementI1_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000141003EB0, (void*)&sub_0000000141003870);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementI2_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000141003EB0, (void*)&sub_00000001410038A0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementI3_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000141003EB0, (void*)&sub_00000001410038D0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementI4_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, const void*))&sub_0000000141003EB0, (void*)&sub_0000000141003950);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementF1_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, void*))&sub_0000000141003EB0, (void*)&sub_0000000141003AB0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementF2_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, const void*))&sub_0000000141003EB0, (void*)&sub_0000000141003C30);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementF3_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, void*))&sub_0000000141003EB0, (void*)&sub_0000000141003D40);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementF4_int_pCtxS", 33 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*, const void*))&sub_0000000141003EB0, (void*)&sub_0000000140FFF4A0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "extractPayloadElementO_int_pCtxS", 32 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000141003E80, (void*)&sub_0000000140FFF6F0);
    bLinked &= Link(TextView_140FFEEA0{ "particleEvent", 13 }, TextView_140FFEEA0{ "initPayload_int_int3_pCtxS", 26 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000141003E50, (void*)&sub_0000000140FFF870);
    tDefinition.tBinding.nIndex = 0;
    bLinked &= Link(TextView_140FFEEA0{ "particleEvent", 13 }, TextView_140FFEEA0{ "appendPayload_int_int_int_pCtxS", 31 }, tDefinition.tBinding);
    return bLinked;
}
