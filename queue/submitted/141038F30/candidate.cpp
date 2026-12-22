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

    __forceinline void SetFunction(void* pNewFunction)
    {
        pFunction = pNewFunction;
        nIndex = g_0000000141D38140;
    }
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

typedef float (*GetValueFn)(void* pContext);
void sub_0000000141005B00(void** ppContext, void* pUnused, GetValueFn pfnGetValue, float* pResult);   // 0x0000000141005B00
void sub_00000001410389C0();   // 0x00000001410389C0
void sub_0000000141038A30();   // 0x0000000141038A30
struct sub_0000000141038A90Strc;
float sub_0000000141038A90(sub_0000000141038A90Strc* p);   // 0x0000000141038A90
struct sub_0000000141038AC0Strc;
float sub_0000000141038AC0(sub_0000000141038AC0Strc* p);   // 0x0000000141038AC0
struct Obj1408B6BB0;
void sub_00000001408B6BB0(Obj1408B6BB0* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));   // 0x00000001408B6BB0
void sub_0000000141038B80();   // 0x0000000141038B80
struct D2Args14061D930Strc;
void sub_000000014061D930(D2Args14061D930Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));   // 0x000000014061D930
void sub_0000000141038CF0();   // 0x0000000141038CF0
void sub_0000000141038850(void** ppObj, void* unused, int (*pfn)(void*), int* pOut);   // 0x0000000141038850
void sub_0000000141038850(void*);   // 0x0000000141038850
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Obj_141038EF0;
int sub_0000000141038EF0(Obj_141038EF0* pThis);   // 0x0000000141038EF0
int sub_0000000141038F10(char* pThis);   // 0x0000000141038F10
struct Unk14103F800Value;
typedef Unk14103F800Value (*Unk14103F800Getter)(void* pSource);
struct Unk14103F800
{
    static void Get(void*, Unk14103F800Getter, float*);   // 0x000000014103F800
    static void Get(void*);   // 0x000000014103F800
    // iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
    static void Get(const void*);   // 0x000000014103F800
    // iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
    static void Get(void*, void*);   // 0x000000014103F800
    // iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
};
struct Ratio_14103CF50;
struct Counter_14103CF50;
Ratio_14103CF50 sub_000000014103CF50(const Counter_14103CF50* pCounter);   // 0x000000014103CF50
struct Pair_14103F7C0;
typedef Pair_14103F7C0 (*Getter_14103F7C0)(void* pSource);
void sub_000000014103F7C0(void** ppSource, void* pUnused, Getter_14103F7C0 pfnGetter, Pair_14103F7C0* pOut);   // 0x000000014103F7C0
void sub_000000014103F7C0(void*);   // 0x000000014103F7C0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F7C0(const void*);   // 0x000000014103F7C0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F7C0(void*, void*);   // 0x000000014103F7C0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Vec2_14103CFA0;
struct Source_14103CFA0;
Vec2_14103CFA0 sub_000000014103CFA0(const Source_14103CFA0* pSource);   // 0x000000014103CFA0
struct Bound_000000014103F770;
struct Vector3_000000014103F770;
typedef Vector3_000000014103F770 (*Getter_000000014103F770)(void* pFirst);
void sub_000000014103F770(Bound_000000014103F770* pBound, void* pUnused, Getter_000000014103F770 pfnGet, Vector3_000000014103F770* pOut);   // 0x000000014103F770
void sub_000000014103F770(void*);   // 0x000000014103F770
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F770(const void*);   // 0x000000014103F770
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F770(void*, void*);   // 0x000000014103F770
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F770(const void*, void*);   // 0x000000014103F770
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F770(void*, const void*);   // 0x000000014103F770
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F770(const void*, const void*);   // 0x000000014103F770
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F770(void*, void*, void*);   // 0x000000014103F770
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Vec3_14103D020;
struct Ref_14103D020;
Vec3_14103D020 sub_000000014103D020(Ref_14103D020 tRef);   // 0x000000014103D020
struct sub_000000014103F730_Value;
typedef sub_000000014103F730_Value (*sub_000000014103F730_Getter)(void* pSource);
void sub_000000014103F730(void** ppSource, void* pUnused, sub_000000014103F730_Getter pfnGet, sub_000000014103F730_Value* pOut);   // 0x000000014103F730
void sub_000000014103F730(void*);   // 0x000000014103F730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F730(const void*);   // 0x000000014103F730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F730(void*, void*);   // 0x000000014103F730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F730(const void*, void*);   // 0x000000014103F730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F730(void*, const void*);   // 0x000000014103F730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F730(const void*, const void*);   // 0x000000014103F730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F730(void*, void*, void*);   // 0x000000014103F730
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct FloatRect_14103D0B0;
struct Source_14103D0B0;
FloatRect_14103D0B0 sub_000000014103D0B0(const Source_14103D0B0* pSource);   // 0x000000014103D0B0
struct D2ResultStrc;
typedef D2ResultStrc (*D2ResolveFn)(void* pKey);
void sub_000000014103F870(void** ppKey, void* pUnused, D2ResolveFn pfnResolve, int* pOut);   // 0x000000014103F870
void sub_000000014103F870(void*);   // 0x000000014103F870
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F870(const void*);   // 0x000000014103F870
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_14103D160;
struct Stream_14103D160;
Value_14103D160 sub_000000014103D160(const Stream_14103D160* pStream);   // 0x000000014103D160
Value_14103D160 sub_000000014103D160(void*);   // 0x000000014103D160
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct sub_000000014103F830_Value;
typedef sub_000000014103F830_Value (*sub_000000014103F830_Getter)(void* pSource);
void sub_000000014103F830(void** ppSource, void* pUnused, sub_000000014103F830_Getter pfnGet, sub_000000014103F830_Value* pOut);   // 0x000000014103F830
void sub_000000014103F830(void*);   // 0x000000014103F830
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103F830(const void*);   // 0x000000014103F830
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_14103D230;
struct Stream_14103D230;
Value_14103D230 sub_000000014103D230(const Stream_14103D230* pStream);   // 0x000000014103D230
Value_14103D230 sub_000000014103D230(void*);   // 0x000000014103D230
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_14103D310;
struct Stream_14103D310;
Value_14103D310 sub_000000014103D310(const Stream_14103D310* pStream);   // 0x000000014103D310
Value_14103D310 sub_000000014103D310(void*);   // 0x000000014103D310
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_14103D400;
struct Stream_14103D400;
Value_14103D400 sub_000000014103D400(const Stream_14103D400* pStream);   // 0x000000014103D400
Value_14103D400 sub_000000014103D400(void*);   // 0x000000014103D400
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_14103D4B0;
struct Stream_14103D4B0;
Value_14103D4B0 sub_000000014103D4B0(const Stream_14103D4B0* pStream);   // 0x000000014103D4B0
Value_14103D4B0 sub_000000014103D4B0(void*);   // 0x000000014103D4B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_14103D5B0;
struct Stream_14103D5B0;
Value_14103D5B0 sub_000000014103D5B0(const Stream_14103D5B0* pStream);   // 0x000000014103D5B0
Value_14103D5B0 sub_000000014103D5B0(void*);   // 0x000000014103D5B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_14103D6B0;
struct Stream_14103D6B0;
Value_14103D6B0 sub_000000014103D6B0(const Stream_14103D6B0* pStream);   // 0x000000014103D6B0
Value_14103D6B0 sub_000000014103D6B0(void*);   // 0x000000014103D6B0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
struct Value_14103D7D0;
struct Stream_14103D7D0;
Value_14103D7D0 sub_000000014103D7D0(const Stream_14103D7D0* pStream);   // 0x000000014103D7D0
Value_14103D7D0 sub_000000014103D7D0(void*);   // 0x000000014103D7D0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void sub_000000014103D8C0();   // 0x000000014103D8C0
void sub_000000014103DA20();   // 0x000000014103DA20
void sub_000000014103DB90();   // 0x000000014103DB90
void sub_000000014103DD10();   // 0x000000014103DD10
void sub_000000014103DE50();   // 0x000000014103DE50
void sub_000000014103DFB0();   // 0x000000014103DFB0
void sub_000000014103E120();   // 0x000000014103E120
void sub_000000014103E2A0();   // 0x000000014103E2A0
void sub_000000014103E3E0();   // 0x000000014103E3E0
void sub_000000014103E5C0();   // 0x000000014103E5C0
void sub_000000014103E790();   // 0x000000014103E790
void sub_000000014103E990();   // 0x000000014103E990
void sub_000000014103EB40();   // 0x000000014103EB40
void sub_000000014103ED30();   // 0x000000014103ED30
void sub_000000014103EF10();   // 0x000000014103EF10
void sub_000000014103F110();   // 0x000000014103F110
struct sub_000000014103F2C0_Value;
struct sub_000000014103F2C0_Source;
sub_000000014103F2C0_Value sub_000000014103F2C0(const sub_000000014103F2C0_Source* pSource);   // 0x000000014103F2C0
struct Vec2_14103F310;
struct Source_14103F310;
Vec2_14103F310 sub_000000014103F310(const Source_14103F310* pSource);   // 0x000000014103F310
struct Vec3_14103F390;
struct Ref_14103F390;
Vec3_14103F390 sub_000000014103F390(Ref_14103F390 tRef);   // 0x000000014103F390
struct Size_14103F420;
struct Ref_14103F420;
Size_14103F420 sub_000000014103F420(Ref_14103F420 tSource);   // 0x000000014103F420
struct Unk14103F700Value;
typedef Unk14103F700Value (*Unk14103F700Getter)(void* pSource, void* pContext);
struct Unk14103F700
{
    static void Get(void*, Unk14103F700Getter, float*);   // 0x000000014103F700
};
void* sub_000000014103F490(void* pThis);   // 0x000000014103F490
struct Bound_000000014103F6B0;
struct Vector2_000000014103F6B0;
typedef Vector2_000000014103F6B0 (*Getter_000000014103F6B0)(void* pFirst, void* pSecond);
void sub_000000014103F6B0(Bound_000000014103F6B0* pBound, void* pUnused, Getter_000000014103F6B0 pfnGet, Vector2_000000014103F6B0* pOut);   // 0x000000014103F6B0
void* sub_000000014103F4B0(void* pThis);   // 0x000000014103F4B0
struct Source_14103F5E0;
struct Value_14103F5E0;
typedef Value_14103F5E0* (*Getter_14103F5E0)(Value_14103F5E0* pValue, void* pFirst, void* pSecond);
void sub_000000014103F5E0(Source_14103F5E0* pSource, void* pUnused, Getter_14103F5E0 pfnGet, Value_14103F5E0* pResult);   // 0x000000014103F5E0
void sub_000000014103F5E0(void*);   // 0x000000014103F5E0
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_000000014103F4D0(void* pThis);   // 0x000000014103F4D0
struct Object_000000014103F590;
struct Value_000000014103F590;
typedef Value_000000014103F590* (*Getter_000000014103F590)(Value_000000014103F590* pResult, void* pFirst, void* pSecond);
void sub_000000014103F590(const Object_000000014103F590* pObject, void* pUnused, Getter_000000014103F590 pfnGet, Value_000000014103F590* pOut);   // 0x000000014103F590
void sub_000000014103F590(void*);   // 0x000000014103F590
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses
void* sub_000000014103F4F0(void* pThis);   // 0x000000014103F4F0
struct sub_000000014103F680_Result;
struct sub_000000014103F680_Source;
typedef sub_000000014103F680_Result (*sub_000000014103F680_Fn)(void* pFirst, void* pSecond);
void sub_000000014103F680(sub_000000014103F680_Source* pSource, void* pUnused, sub_000000014103F680_Fn pfn, int* pOut);   // 0x000000014103F680
void* sub_000000014103F510(void* pThis);   // 0x000000014103F510
struct Object_000000014103F630;
struct Value_000000014103F630;
typedef Value_000000014103F630* (*Getter_000000014103F630)(Value_000000014103F630* pResult, void* pFirst, void* pSecond);
void sub_000000014103F630(const Object_000000014103F630* pObject, void* pUnused, Getter_000000014103F630 pfnGet, Value_000000014103F630* pOut);   // 0x000000014103F630
void* sub_000000014103F530(void* pThis);   // 0x000000014103F530
void* sub_000000014103F550(void* pThis);   // 0x000000014103F550
void* sub_000000014103F570(void* pThis);   // 0x000000014103F570
struct sub_00000001408B6BA0_Object;
void sub_00000001408B6BA0(sub_00000001408B6BA0_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));   // 0x00000001408B6BA0
struct sub_0000000141038F20_Object;
void sub_0000000141038F20(const sub_0000000141038F20_Object* pObject);   // 0x0000000141038F20
int sub_0000000140087430();   // 0x0000000140087430
int sub_0000000140087430(void*);   // 0x0000000140087430
// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses

__forceinline bool Link(const TextView_141083170& tScope, const TextView_141083170& tName, const Binding_141083170& tBinding)
{
    Mangled_141083170 tMangled;
    if (!sub_00000001407E3D30(&tMangled, &tScope, &tName))
        return false;
    return sub_00000001407E3B20(g_0000000141DE7250, &tMangled.tSymbol, &tBinding) != 0;
}

// Gives the compiler of the scripts the code of 59 built-in functions. False when any could not be added.
// 0x0000000141038F30
bool sub_0000000141038F30()
{
    Definition_141083170 tDefinition;
    tDefinition.tBinding.Set((void*)&sub_0000000141005B00, (void*)&sub_00000001410389C0);
    const bool bFirst = Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.lod_pCtxS", 13 }, tDefinition.tBinding);
    bool bLinked = bFirst;
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141038A30);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.lodBias_pCtxS", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141038A90);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.lodDistanceMin_pCtxS", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141038AC0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.lodDistanceMax_pCtxS", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_00000001408B6BB0, (void*)&sub_0000000141038B80);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.lodQueryPoint_float3_pCtxS", 30 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_000000014061D930, (void*)&sub_0000000141038CF0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.lodQueryBox_float3_float3_pCtxS", 35 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, int (*)(void*), int*))&sub_0000000141038850, (void*)&sub_0000000141038EF0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.updateRate_pCtxS", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)&sub_0000000141038F10);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.frameStep_pCtxS", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, Unk14103F800Getter, float*))&Unk14103F800::Get, (void*)&sub_000000014103CF50);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.ratio_bool", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, Getter_14103F7C0, Pair_14103F7C0*))&sub_000000014103F7C0, (void*)&sub_000000014103CFA0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.ratio_bool2", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(Bound_000000014103F770*, void*, Getter_000000014103F770, Vector3_000000014103F770*))&sub_000000014103F770, (void*)&sub_000000014103D020);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.ratio_bool3", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, sub_000000014103F730_Getter, sub_000000014103F730_Value*))&sub_000000014103F730, (void*)&sub_000000014103D0B0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.ratio_bool4", 20 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, D2ResolveFn, int*))&sub_000000014103F870, (void*)(Value_14103D160 (*)(const Stream_14103D160*))&sub_000000014103D160);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.any_bool", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, sub_000000014103F830_Getter, sub_000000014103F830_Value*))&sub_000000014103F830, (void*)(Value_14103D230 (*)(const Stream_14103D230*))&sub_000000014103D230);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.any_bool2", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_000000014103F770, (void*)(Value_14103D310 (*)(const Stream_14103D310*))&sub_000000014103D310);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.any_bool3", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_000000014103F730, (void*)(Value_14103D400 (*)(const Stream_14103D400*))&sub_000000014103D400);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.any_bool4", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, D2ResolveFn, int*))&sub_000000014103F870, (void*)(Value_14103D4B0 (*)(const Stream_14103D4B0*))&sub_000000014103D4B0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.all_bool", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, sub_000000014103F830_Getter, sub_000000014103F830_Value*))&sub_000000014103F830, (void*)(Value_14103D5B0 (*)(const Stream_14103D5B0*))&sub_000000014103D5B0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.all_bool2", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_000000014103F770, (void*)(Value_14103D6B0 (*)(const Stream_14103D6B0*))&sub_000000014103D6B0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.all_bool3", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_000000014103F730, (void*)(Value_14103D7D0 (*)(const Stream_14103D7D0*))&sub_000000014103D7D0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.all_bool4", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, D2ResolveFn, int*))&sub_000000014103F870, (void*)(Value_14103D160 (*)(void*))&sub_000000014103D160);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.or_int", 15 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, sub_000000014103F830_Getter, sub_000000014103F830_Value*))&sub_000000014103F830, (void*)(Value_14103D230 (*)(void*))&sub_000000014103D230);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.or_int2", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_000000014103F770, (void*)(Value_14103D310 (*)(void*))&sub_000000014103D310);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.or_int3", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_000000014103F730, (void*)(Value_14103D400 (*)(void*))&sub_000000014103D400);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.or_int4", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, D2ResolveFn, int*))&sub_000000014103F870, (void*)(Value_14103D4B0 (*)(void*))&sub_000000014103D4B0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.and_int", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void**, void*, sub_000000014103F830_Getter, sub_000000014103F830_Value*))&sub_000000014103F830, (void*)(Value_14103D5B0 (*)(void*))&sub_000000014103D5B0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.and_int2", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_000000014103F770, (void*)(Value_14103D6B0 (*)(void*))&sub_000000014103D6B0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.and_int3", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, void*))&sub_000000014103F730, (void*)(Value_14103D7D0 (*)(void*))&sub_000000014103D7D0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.and_int4", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&Unk14103F800::Get, (void*)&sub_000000014103D8C0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.min_float", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_000000014103F7C0, (void*)&sub_000000014103DA20);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.min_float2", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_000000014103F770, (void*)&sub_000000014103DB90);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.min_float3", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_000000014103F730, (void*)&sub_000000014103DD10);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.min_float4", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&Unk14103F800::Get, (void*)&sub_000000014103DE50);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.max_float", 18 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_000000014103F7C0, (void*)&sub_000000014103DFB0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.max_float2", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_000000014103F770, (void*)&sub_000000014103E120);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.max_float3", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_000000014103F730, (void*)&sub_000000014103E2A0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.max_float4", 19 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_000000014103F870, (void*)&sub_000000014103E3E0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.min_int", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_000000014103F830, (void*)&sub_000000014103E5C0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.min_int2", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, const void*))&sub_000000014103F770, (void*)&sub_000000014103E790);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.min_int3", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*, const void*))&sub_000000014103F730, (void*)&sub_000000014103E990);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.min_int4", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_000000014103F870, (void*)&sub_000000014103EB40);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.max_int", 16 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const void*))&sub_000000014103F830, (void*)&sub_000000014103ED30);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.max_int2", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, void*))&sub_000000014103F770, (void*)&sub_000000014103EF10);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.max_int3", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*, void*))&sub_000000014103F730, (void*)&sub_000000014103F110);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.max_int4", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&Unk14103F800::Get, (void*)&sub_000000014103F2C0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.average_float", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, void*))&sub_000000014103F7C0, (void*)&sub_000000014103F310);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.average_float2", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_000000014103F770, (void*)&sub_000000014103F390);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.average_float3", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*, const void*))&sub_000000014103F730, (void*)&sub_000000014103F420);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.average_float4", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&Unk14103F700::Get, (void*)&sub_000000014103F490);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.sum_float_pCtxS", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_000000014103F6B0, (void*)&sub_000000014103F4B0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.sum_float2_pCtxS", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(Source_14103F5E0*, void*, Getter_14103F5E0, Value_14103F5E0*))&sub_000000014103F5E0, (void*)&sub_000000014103F4D0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.sum_float3_pCtxS", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(const Object_000000014103F590*, void*, Getter_000000014103F590, Value_000000014103F590*))&sub_000000014103F590, (void*)&sub_000000014103F4F0);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.sum_float4_pCtxS", 25 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_000000014103F680, (void*)&sub_000000014103F510);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.sum_int_pCtxS", 22 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_000000014103F630, (void*)&sub_000000014103F530);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.sum_int2_pCtxS", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_000000014103F5E0, (void*)&sub_000000014103F550);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.sum_int3_pCtxS", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_000000014103F590, (void*)&sub_000000014103F570);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.sum_int4_pCtxS", 23 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)&sub_00000001408B6BA0, (void*)&sub_0000000141038F20);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.wave.id_pCtxS", 17 }, tDefinition.tBinding);
    tDefinition.tBinding.Set((void*)(void (*)(void*))&sub_0000000141038850, (void*)(int (*)())&sub_0000000140087430);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.isRunningOnGPU_pCtxS", 24 }, tDefinition.tBinding);
    tDefinition.tBinding.SetFunction((void*)(int (*)(void*))&sub_0000000140087430);
    bLinked &= Link(TextView_141083170{ nullptr, 0 }, TextView_141083170{ "sim.backendType_pCtxS", 21 }, tDefinition.tBinding);
    return bLinked;
}
