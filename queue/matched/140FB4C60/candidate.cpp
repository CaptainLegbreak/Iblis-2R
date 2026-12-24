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

    __forceinline void SetFunction(void* pNewFunction)
    {
        pFunction = pNewFunction;
        nIndex = g_0000000141C48F60;
    }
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

typedef float (*GetValueFn)(void* pContext);
void sub_0000000140F81830(void** ppContext, void* pUnused, GetValueFn pfnGetValue, float* pResult);   // 0x0000000140F81830
void sub_0000000140FB46F0();   // 0x0000000140FB46F0
void sub_0000000140FB4760();   // 0x0000000140FB4760
struct sub_0000000140FB47C0Strc;
float sub_0000000140FB47C0(sub_0000000140FB47C0Strc* p);   // 0x0000000140FB47C0
struct sub_0000000140FB47F0Strc;
float sub_0000000140FB47F0(sub_0000000140FB47F0Strc* p);   // 0x0000000140FB47F0
struct Obj140845730;
void sub_0000000140845730(Obj140845730* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x0000000140845730
void sub_0000000140FB48B0();   // 0x0000000140FB48B0
struct D2Args1405ADFD0Strc;
void sub_00000001405ADFD0(D2Args1405ADFD0Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x00000001405ADFD0
void sub_0000000140FB4A20();   // 0x0000000140FB4A20
void sub_0000000140FB4580(void** ppObj, void* unused, int (*pfn)(void*), int* pOut);   // 0x0000000140FB4580
void sub_0000000140FB4580(void*);   // 0x0000000140FB4580
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Obj_140FB4C20;
int sub_0000000140FB4C20(Obj_140FB4C20* pThis);   // 0x0000000140FB4C20
int sub_0000000140FB4C40(char* pThis);   // 0x0000000140FB4C40
struct Unk140FBB530Value;
typedef Unk140FBB530Value (*Unk140FBB530Getter)(void* pSource);
struct Unk140FBB530
{
    static void Get(void*, Unk140FBB530Getter, float*);   // 0x0000000140FBB530
    static void Get(void*);   // 0x0000000140FBB530
    // iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
    static void Get(const void*);   // 0x0000000140FBB530
    // iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
    static void Get(void*, void*);   // 0x0000000140FBB530
    // iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
};
struct Ratio_140FB8C80;
struct Counter_140FB8C80;
Ratio_140FB8C80 sub_0000000140FB8C80(const Counter_140FB8C80* pCounter);   // 0x0000000140FB8C80
struct Pair_140FBB4F0;
typedef Pair_140FBB4F0 (*Getter_140FBB4F0)(void* pSource);
void sub_0000000140FBB4F0(void** ppSource, void* pUnused, Getter_140FBB4F0 pfnGetter, Pair_140FBB4F0* pOut);   // 0x0000000140FBB4F0
void sub_0000000140FBB4F0(void*);   // 0x0000000140FBB4F0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB4F0(const void*);   // 0x0000000140FBB4F0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB4F0(void*, void*);   // 0x0000000140FBB4F0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Vec2_140FB8CD0;
struct Source_140FB8CD0;
Vec2_140FB8CD0 sub_0000000140FB8CD0(const Source_140FB8CD0* pSource);   // 0x0000000140FB8CD0
struct Bound_0000000140FBB4A0;
struct Vector3_0000000140FBB4A0;
typedef Vector3_0000000140FBB4A0 (*Getter_0000000140FBB4A0)(void* pFirst);
void sub_0000000140FBB4A0(Bound_0000000140FBB4A0* pBound, void* pUnused, Getter_0000000140FBB4A0 pfnGet, Vector3_0000000140FBB4A0* pOut);   // 0x0000000140FBB4A0
void sub_0000000140FBB4A0(void*);   // 0x0000000140FBB4A0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB4A0(const void*);   // 0x0000000140FBB4A0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB4A0(void*, void*);   // 0x0000000140FBB4A0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB4A0(const void*, void*);   // 0x0000000140FBB4A0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB4A0(void*, const void*);   // 0x0000000140FBB4A0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB4A0(const void*, const void*);   // 0x0000000140FBB4A0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB4A0(void*, void*, void*);   // 0x0000000140FBB4A0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Vec3_140FB8D50;
struct Ref_140FB8D50;
Vec3_140FB8D50 sub_0000000140FB8D50(Ref_140FB8D50 tRef);   // 0x0000000140FB8D50
struct sub_0000000140FBB460_Value;
typedef sub_0000000140FBB460_Value (*sub_0000000140FBB460_Getter)(void* pSource);
void sub_0000000140FBB460(void** ppSource, void* pUnused, sub_0000000140FBB460_Getter pfnGet, sub_0000000140FBB460_Value* pOut);   // 0x0000000140FBB460
void sub_0000000140FBB460(void*);   // 0x0000000140FBB460
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB460(const void*);   // 0x0000000140FBB460
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB460(void*, void*);   // 0x0000000140FBB460
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB460(const void*, void*);   // 0x0000000140FBB460
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB460(void*, const void*);   // 0x0000000140FBB460
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB460(const void*, const void*);   // 0x0000000140FBB460
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB460(void*, void*, void*);   // 0x0000000140FBB460
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct FloatRect_140FB8DE0;
struct Source_140FB8DE0;
FloatRect_140FB8DE0 sub_0000000140FB8DE0(const Source_140FB8DE0* pSource);   // 0x0000000140FB8DE0
struct D2ResultStrc;
typedef D2ResultStrc (*D2ResolveFn)(void* pKey);
void sub_0000000140FBB5A0(void** ppKey, void* pUnused, D2ResolveFn pfnResolve, int* pOut);   // 0x0000000140FBB5A0
void sub_0000000140FBB5A0(void*);   // 0x0000000140FBB5A0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB5A0(const void*);   // 0x0000000140FBB5A0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_140FB8E90;
struct Stream_140FB8E90;
Value_140FB8E90 sub_0000000140FB8E90(const Stream_140FB8E90* pStream);   // 0x0000000140FB8E90
Value_140FB8E90 sub_0000000140FB8E90(void*);   // 0x0000000140FB8E90
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct sub_0000000140FBB560_Value;
typedef sub_0000000140FBB560_Value (*sub_0000000140FBB560_Getter)(void* pSource);
void sub_0000000140FBB560(void** ppSource, void* pUnused, sub_0000000140FBB560_Getter pfnGet, sub_0000000140FBB560_Value* pOut);   // 0x0000000140FBB560
void sub_0000000140FBB560(void*);   // 0x0000000140FBB560
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FBB560(const void*);   // 0x0000000140FBB560
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_140FB8F60;
struct Stream_140FB8F60;
Value_140FB8F60 sub_0000000140FB8F60(const Stream_140FB8F60* pStream);   // 0x0000000140FB8F60
Value_140FB8F60 sub_0000000140FB8F60(void*);   // 0x0000000140FB8F60
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_140FB9040;
struct Stream_140FB9040;
Value_140FB9040 sub_0000000140FB9040(const Stream_140FB9040* pStream);   // 0x0000000140FB9040
Value_140FB9040 sub_0000000140FB9040(void*);   // 0x0000000140FB9040
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_140FB9130;
struct Stream_140FB9130;
Value_140FB9130 sub_0000000140FB9130(const Stream_140FB9130* pStream);   // 0x0000000140FB9130
Value_140FB9130 sub_0000000140FB9130(void*);   // 0x0000000140FB9130
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_140FB91E0;
struct Stream_140FB91E0;
Value_140FB91E0 sub_0000000140FB91E0(const Stream_140FB91E0* pStream);   // 0x0000000140FB91E0
Value_140FB91E0 sub_0000000140FB91E0(void*);   // 0x0000000140FB91E0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_140FB92E0;
struct Stream_140FB92E0;
Value_140FB92E0 sub_0000000140FB92E0(const Stream_140FB92E0* pStream);   // 0x0000000140FB92E0
Value_140FB92E0 sub_0000000140FB92E0(void*);   // 0x0000000140FB92E0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_140FB93E0;
struct Stream_140FB93E0;
Value_140FB93E0 sub_0000000140FB93E0(const Stream_140FB93E0* pStream);   // 0x0000000140FB93E0
Value_140FB93E0 sub_0000000140FB93E0(void*);   // 0x0000000140FB93E0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_140FB9500;
struct Stream_140FB9500;
Value_140FB9500 sub_0000000140FB9500(const Stream_140FB9500* pStream);   // 0x0000000140FB9500
Value_140FB9500 sub_0000000140FB9500(void*);   // 0x0000000140FB9500
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_0000000140FB95F0();   // 0x0000000140FB95F0
void sub_0000000140FB9750();   // 0x0000000140FB9750
void sub_0000000140FB98C0();   // 0x0000000140FB98C0
void sub_0000000140FB9A40();   // 0x0000000140FB9A40
void sub_0000000140FB9B80();   // 0x0000000140FB9B80
void sub_0000000140FB9CE0();   // 0x0000000140FB9CE0
void sub_0000000140FB9E50();   // 0x0000000140FB9E50
void sub_0000000140FB9FD0();   // 0x0000000140FB9FD0
void sub_0000000140FBA110();   // 0x0000000140FBA110
void sub_0000000140FBA2F0();   // 0x0000000140FBA2F0
void sub_0000000140FBA4C0();   // 0x0000000140FBA4C0
void sub_0000000140FBA6C0();   // 0x0000000140FBA6C0
void sub_0000000140FBA870();   // 0x0000000140FBA870
void sub_0000000140FBAA60();   // 0x0000000140FBAA60
void sub_0000000140FBAC40();   // 0x0000000140FBAC40
void sub_0000000140FBAE40();   // 0x0000000140FBAE40
struct sub_0000000140FBAFF0_Value;
struct sub_0000000140FBAFF0_Source;
sub_0000000140FBAFF0_Value sub_0000000140FBAFF0(const sub_0000000140FBAFF0_Source* pSource);   // 0x0000000140FBAFF0
struct Vec2_140FBB040;
struct Source_140FBB040;
Vec2_140FBB040 sub_0000000140FBB040(const Source_140FBB040* pSource);   // 0x0000000140FBB040
struct Vec3_140FBB0C0;
struct Ref_140FBB0C0;
Vec3_140FBB0C0 sub_0000000140FBB0C0(Ref_140FBB0C0 tRef);   // 0x0000000140FBB0C0
struct Size_140FBB150;
struct Ref_140FBB150;
Size_140FBB150 sub_0000000140FBB150(Ref_140FBB150 tSource);   // 0x0000000140FBB150
struct Unk140FBB430Value;
typedef Unk140FBB430Value (*Unk140FBB430Getter)(void* pSource, void* pContext);
struct Unk140FBB430
{
    static void Get(void*, Unk140FBB430Getter, float*);   // 0x0000000140FBB430
};
void* sub_0000000140FBB1C0(void* pThis);   // 0x0000000140FBB1C0
struct Bound_0000000140FBB3E0;
struct Vector2_0000000140FBB3E0;
typedef Vector2_0000000140FBB3E0 (*Getter_0000000140FBB3E0)(void* pFirst, void* pSecond);
void sub_0000000140FBB3E0(Bound_0000000140FBB3E0* pBound, void* pUnused, Getter_0000000140FBB3E0 pfnGet, Vector2_0000000140FBB3E0* pOut);   // 0x0000000140FBB3E0
void* sub_0000000140FBB1E0(void* pThis);   // 0x0000000140FBB1E0
struct Source_140FBB310;
struct Value_140FBB310;
typedef Value_140FBB310* (*Getter_140FBB310)(Value_140FBB310* pValue, void* pFirst, void* pSecond);
void sub_0000000140FBB310(Source_140FBB310* pSource, void* pUnused, Getter_140FBB310 pfnGet, Value_140FBB310* pResult);   // 0x0000000140FBB310
void sub_0000000140FBB310(void*);   // 0x0000000140FBB310
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_0000000140FBB200(void* pThis);   // 0x0000000140FBB200
struct Object_0000000140FBB2C0;
struct Value_0000000140FBB2C0;
typedef Value_0000000140FBB2C0* (*Getter_0000000140FBB2C0)(Value_0000000140FBB2C0* pResult, void* pFirst, void* pSecond);
void sub_0000000140FBB2C0(const Object_0000000140FBB2C0* pObject, void* pUnused, Getter_0000000140FBB2C0 pfnGet, Value_0000000140FBB2C0* pOut);   // 0x0000000140FBB2C0
void sub_0000000140FBB2C0(void*);   // 0x0000000140FBB2C0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_0000000140FBB220(void* pThis);   // 0x0000000140FBB220
struct sub_0000000140FBB3B0_Result;
struct sub_0000000140FBB3B0_Source;
typedef sub_0000000140FBB3B0_Result (*sub_0000000140FBB3B0_Fn)(void* pFirst, void* pSecond);
void sub_0000000140FBB3B0(sub_0000000140FBB3B0_Source* pSource, void* pUnused, sub_0000000140FBB3B0_Fn pfn, int* pOut);   // 0x0000000140FBB3B0
void* sub_0000000140FBB240(void* pThis);   // 0x0000000140FBB240
struct Object_0000000140FBB360;
struct Value_0000000140FBB360;
typedef Value_0000000140FBB360* (*Getter_0000000140FBB360)(Value_0000000140FBB360* pResult, void* pFirst, void* pSecond);
void sub_0000000140FBB360(const Object_0000000140FBB360* pObject, void* pUnused, Getter_0000000140FBB360 pfnGet, Value_0000000140FBB360* pOut);   // 0x0000000140FBB360
void* sub_0000000140FBB260(void* pThis);   // 0x0000000140FBB260
void* sub_0000000140FBB280(void* pThis);   // 0x0000000140FBB280
void* sub_0000000140FBB2A0(void* pThis);   // 0x0000000140FBB2A0
struct sub_0000000140845720_Object;
void sub_0000000140845720(sub_0000000140845720_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x0000000140845720
struct sub_0000000140FB4C50_Object;
void sub_0000000140FB4C50(const sub_0000000140FB4C50_Object* pObject);   // 0x0000000140FB4C50
int sub_0000000140078600();   // 0x0000000140078600
int sub_0000000140078600(void*);   // 0x0000000140078600
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses

__forceinline bool Link(const TextView_140FFEEA0& tScope, const TextView_140FFEEA0& tName, const Binding_140FFEEA0& tBinding)
{
    Mangled_140FFEEA0 tMangled;
    if (!sub_0000000140772C10(&tMangled, &tScope, &tName))
        return false;
    return sub_0000000140772A00(g_0000000141CF8038, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 59 built-in functions. False when any could not be added.
// 0x0000000140FB4C60
bool sub_0000000140FB4C60()
{
    Definition_140FFEEA0 tDefinition;
    tDefinition.tBinding.Set((void*)&sub_0000000140F81830, (void*)&sub_0000000140FB46F0);
    const bool bFirst = Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.lod_pCtxS", 13 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB4760);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.lodBias_pCtxS", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB47C0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.lodDistanceMin_pCtxS", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB47F0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.lodDistanceMax_pCtxS", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140845730, (void*)&sub_0000000140FB48B0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.lodQueryPoint_float3_pCtxS", 30 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_00000001405ADFD0, (void*)&sub_0000000140FB4A20);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.lodQueryBox_float3_float3_pCtxS", 35 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, int (*)(void*), int*))&sub_0000000140FB4580, (void*)&sub_0000000140FB4C20);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.updateRate_pCtxS", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000140FB4C40);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.frameStep_pCtxS", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, Unk140FBB530Getter, float*))&Unk140FBB530::Get, (void*)&sub_0000000140FB8C80);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.ratio_bool", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, Getter_140FBB4F0, Pair_140FBB4F0*))&sub_0000000140FBB4F0, (void*)&sub_0000000140FB8CD0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.ratio_bool2", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(Bound_0000000140FBB4A0*, void*, Getter_0000000140FBB4A0, Vector3_0000000140FBB4A0*))&sub_0000000140FBB4A0, (void*)&sub_0000000140FB8D50);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.ratio_bool3", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, sub_0000000140FBB460_Getter, sub_0000000140FBB460_Value*))&sub_0000000140FBB460, (void*)&sub_0000000140FB8DE0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.ratio_bool4", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, D2ResolveFn, int*))&sub_0000000140FBB5A0, (void*)(Value_140FB8E90 (*)(const Stream_140FB8E90*))&sub_0000000140FB8E90);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.any_bool", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, sub_0000000140FBB560_Getter, sub_0000000140FBB560_Value*))&sub_0000000140FBB560, (void*)(Value_140FB8F60 (*)(const Stream_140FB8F60*))&sub_0000000140FB8F60);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.any_bool2", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140FBB4A0, (void*)(Value_140FB9040 (*)(const Stream_140FB9040*))&sub_0000000140FB9040);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.any_bool3", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140FBB460, (void*)(Value_140FB9130 (*)(const Stream_140FB9130*))&sub_0000000140FB9130);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.any_bool4", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, D2ResolveFn, int*))&sub_0000000140FBB5A0, (void*)(Value_140FB91E0 (*)(const Stream_140FB91E0*))&sub_0000000140FB91E0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.all_bool", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, sub_0000000140FBB560_Getter, sub_0000000140FBB560_Value*))&sub_0000000140FBB560, (void*)(Value_140FB92E0 (*)(const Stream_140FB92E0*))&sub_0000000140FB92E0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.all_bool2", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000140FBB4A0, (void*)(Value_140FB93E0 (*)(const Stream_140FB93E0*))&sub_0000000140FB93E0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.all_bool3", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000140FBB460, (void*)(Value_140FB9500 (*)(const Stream_140FB9500*))&sub_0000000140FB9500);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.all_bool4", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, D2ResolveFn, int*))&sub_0000000140FBB5A0, (void*)(Value_140FB8E90 (*)(void*))&sub_0000000140FB8E90);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.or_int", 15 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, sub_0000000140FBB560_Getter, sub_0000000140FBB560_Value*))&sub_0000000140FBB560, (void*)(Value_140FB8F60 (*)(void*))&sub_0000000140FB8F60);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.or_int2", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140FBB4A0, (void*)(Value_140FB9040 (*)(void*))&sub_0000000140FB9040);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.or_int3", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140FBB460, (void*)(Value_140FB9130 (*)(void*))&sub_0000000140FB9130);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.or_int4", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, D2ResolveFn, int*))&sub_0000000140FBB5A0, (void*)(Value_140FB91E0 (*)(void*))&sub_0000000140FB91E0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.and_int", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, sub_0000000140FBB560_Getter, sub_0000000140FBB560_Value*))&sub_0000000140FBB560, (void*)(Value_140FB92E0 (*)(void*))&sub_0000000140FB92E0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.and_int2", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000140FBB4A0, (void*)(Value_140FB93E0 (*)(void*))&sub_0000000140FB93E0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.and_int3", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_0000000140FBB460, (void*)(Value_140FB9500 (*)(void*))&sub_0000000140FB9500);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.and_int4", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&Unk140FBB530::Get, (void*)&sub_0000000140FB95F0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.min_float", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140FBB4F0, (void*)&sub_0000000140FB9750);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.min_float2", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140FBB4A0, (void*)&sub_0000000140FB98C0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.min_float3", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140FBB460, (void*)&sub_0000000140FB9A40);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.min_float4", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&Unk140FBB530::Get, (void*)&sub_0000000140FB9B80);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.max_float", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000140FBB4F0, (void*)&sub_0000000140FB9CE0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.max_float2", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140FBB4A0, (void*)&sub_0000000140FB9E50);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.max_float3", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140FBB460, (void*)&sub_0000000140FB9FD0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.max_float4", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140FBB5A0, (void*)&sub_0000000140FBA110);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.min_int", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140FBB560, (void*)&sub_0000000140FBA2F0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.min_int2", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, const void*))&sub_0000000140FBB4A0, (void*)&sub_0000000140FBA4C0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.min_int3", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, const void*))&sub_0000000140FBB460, (void*)&sub_0000000140FBA6C0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.min_int4", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000140FBB5A0, (void*)&sub_0000000140FBA870);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.max_int", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_0000000140FBB560, (void*)&sub_0000000140FBAA60);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.max_int2", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, void*))&sub_0000000140FBB4A0, (void*)&sub_0000000140FBAC40);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.max_int3", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, void*))&sub_0000000140FBB460, (void*)&sub_0000000140FBAE40);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.max_int4", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&Unk140FBB530::Get, (void*)&sub_0000000140FBAFF0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.average_float", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_0000000140FBB4F0, (void*)&sub_0000000140FBB040);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.average_float2", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140FBB4A0, (void*)&sub_0000000140FBB0C0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.average_float3", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_0000000140FBB460, (void*)&sub_0000000140FBB150);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.average_float4", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&Unk140FBB430::Get, (void*)&sub_0000000140FBB1C0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.sum_float_pCtxS", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140FBB3E0, (void*)&sub_0000000140FBB1E0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.sum_float2_pCtxS", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(Source_140FBB310*, void*, Getter_140FBB310, Value_140FBB310*))&sub_0000000140FBB310, (void*)&sub_0000000140FBB200);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.sum_float3_pCtxS", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const Object_0000000140FBB2C0*, void*, Getter_0000000140FBB2C0, Value_0000000140FBB2C0*))&sub_0000000140FBB2C0, (void*)&sub_0000000140FBB220);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.sum_float4_pCtxS", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140FBB3B0, (void*)&sub_0000000140FBB240);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.sum_int_pCtxS", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140FBB360, (void*)&sub_0000000140FBB260);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.sum_int2_pCtxS", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140FBB310, (void*)&sub_0000000140FBB280);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.sum_int3_pCtxS", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140FBB2C0, (void*)&sub_0000000140FBB2A0);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.sum_int4_pCtxS", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_0000000140845720, (void*)&sub_0000000140FB4C50);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.wave.id_pCtxS", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000140FB4580, (void*)(int (*)())&sub_0000000140078600);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.isRunningOnGPU_pCtxS", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)(int (*)(void*))&sub_0000000140078600);
    bLinked &= Link(TextView_140FFEEA0{ nullptr, 0 }, TextView_140FFEEA0{ "sim.backendType_pCtxS", 21 }, tDefinition.tBinding);
    return bLinked;
}
