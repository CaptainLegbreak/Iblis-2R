exec(open('/home/claude/s/en.py').read()); exec(open('/home/claude/s/vb5.py').read().split("if __name__")[0].split('\n',3)[3])
A=set(sys.argv[1:]); PA=['nnn','ntn']
def e(v,*a,**k):
    if not A or v in A: en(v,*a,**k)
MV='''    InPlaceArray(InPlaceArray&& tOther) : InPlaceArray() { %s; }
'''
def ip(call): return IP.replace('};\n',MV%call+'};\n') if call else IP
D57=Fn('14057ED20')
IP57=lambda : None
e('1405C5A60','Record_1405D0510','''#include <memory>
@1@struct Record_1405D0510
{
    void* pFirst@0@;                                   // 0x00
    std::unique_ptr<void, void (*)(void*)> tOwned;  // 0x08, the deleter, then the pointer
    void* aData[3];                                 // 0x18
};
'''.replace('#include <memory>\n',''),[['']],Ps=PA,arg='m',umove=('1405D0510',3),copyr='move',change='inline') if 0 else None
e('1405C5A60','Record_1405D0510','''#include <memory>
#include <functional>
struct Record_1405D0510
{
    void* pFirst;                                   // 0x00
    @0@  // 0x08, the deleter, then the pointer
    void* aData[3];                                 // 0x18
    @1@
};
''',[['std::unique_ptr<void, void (*)(void*)> tOwned;'],['','Record_1405D0510(Record_1405D0510&& t) : pFirst(t.pFirst), tOwned(std::move(t.tOwned)) { aData[0] = t.aData[0]; aData[1] = t.aData[1]; aData[2] = t.aData[2]; }']],Ps=PA,arg='m',umove=('1405D0510',3),copyr='move',change='inline')
e('1405B6BE0','Element_1405BB780','''#include <xmmintrin.h>
struct Vector4 { __m128 v; @0@ };
struct Row2 { __m128 a, b; };
struct Element_1405BB780
{
    @1@
    @2@
};
''',[['','Vector4() {}','Vector4() : v(_mm_setzero_ps()) {} Vector4(const Vector4& t) : v(t.v) {}'],['Vector4 a, b, c, d, e, f;','Row2 a, b, c;','Vector4 a[6];','__m128 a, b, c, d, e, f;'],['','Element_1405BB780() {} Element_1405BB780(const Element_1405BB780& t) = default;','int nDummy() const { return 0; } Element_1405BB780(const Element_1405BB780&) = default; Element_1405BB780& operator=(const Element_1405BB780&);']],Ps=PA,arg='c',umove='inline',copyr='inline',change='1405BB780')
e('1405B69A0','Record_1405BB710','''extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    long nUses;    // 0x08
    long nWeaks;   // 0x0C

    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
};
struct WeakRef
{
    void* pObject;         // 0x00
    RefCount* pRefCount;   // 0x08

    WeakRef(const WeakRef& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount)
            _InterlockedExchangeAdd(&pRefCount->nWeaks, 1);
    }
    WeakRef(WeakRef&& t) : pObject(t.pObject), pRefCount(t.pRefCount) { t.pRefCount = nullptr; }
    ~WeakRef()
    {
        if (pRefCount)
            pRefCount->ReleaseWeak();
    }
};
struct Vector3 { float x, y, z; };
struct Quaternion { float x, y, z, w; };
struct Record_1405BB710
{
    void* pFirst;                // 0x00
    WeakRef tOwner;              // 0x08
    Vector3 tPosition;           // 0x18
    Quaternion tRotation;        // 0x24
};
''',[['']],Ps=PA,arg='m',umove='1405BB710',copyr='loop',change='inline')
e('1405B6520','Record_1405BB5F0',ip(D57.call('this','&tOther')).replace('template <int',''+Fn('14057ED20').decl()+'template <int',1)+'''struct Record_1405BB5F0
{
    InPlaceArray<0x40, 4> tItems;   // 0x00
    int nValue;                     // 0x58
    void* pValue;                   // 0x60

    Record_1405BB5F0(const Record_1405BB5F0& tOther);
    Record_1405BB5F0(Record_1405BB5F0&& tOther) @0@ {}
    ~Record_1405BB5F0();
};
''',[[': tItems(static_cast<InPlaceArray<0x40, 4>&&>(tOther.tItems)), nValue(tOther.nValue), pValue(tOther.pValue)']],Ps=PA,arg='m',umove='1405BB5F0',copyr='loop',change='inline',drange='1405973C0',construct=('1405587A0','c'))
e('1405B6390','Record_1405C0740',ip('sub_00000001401B05F0(reinterpret_cast<Array_1401B05F0*>(this), reinterpret_cast<Array_1401B05F0*>(&tOther))').replace('// An array','struct Array_1401B05F0;\nvoid sub_00000001401B05F0(Array_1401B05F0* pThis, Array_1401B05F0* pOther);   // 0x00000001401B05F0\n// An array',1)+'''struct Material_1408F88A0
{
    void* aData[0x70 / 8];

    Material_1408F88A0(Material_1408F88A0&& tOther);   // 0x00000001408F88A0
    ~Material_1408F88A0();
};
struct Record_1405C0740
{
    int nValue;                       // 0x00
    Material_1408F88A0 tMaterial;     // 0x08
    InPlaceArray<0x1C0, 4> tItems;    // 0x78

    Record_1405C0740(Record_1405C0740&&) = default;
};
''',[['']],Ps=PA,arg='m',umove=('1405C0740',3),copyr='move',change='1405BB550')
