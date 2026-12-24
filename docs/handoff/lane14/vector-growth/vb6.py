exec(open('/home/claude/s/en.py').read()); exec(open('/home/claude/s/vb5.py').read().split("if __name__")[0].split('\n',3)[3])
A=set(sys.argv[1:]); PA=['nnn','ntn']
def e(v,*a,**k):
    if not A or v in A: en(v,*a,**k)
MV='''    InPlaceArray(InPlaceArray&& tOther) : InPlaceArray() { %s; }
'''
def ip(call): return IP.replace('};\n',MV%call+'};\n') if call else IP
D57=Fn('140510310')
IP57=lambda : None
e('140556EB0','Record_140561960','''#include <memory>
@1@struct Record_140561960
{
    void* pFirst@0@;                                   // 0x00
    std::unique_ptr<void, void (*)(void*)> tOwned;  // 0x08, the deleter, then the pointer
    void* aData[3];                                 // 0x18
};
'''.replace('#include <memory>\n',''),[['']],Ps=PA,arg='m',umove=('140561960',3),copyr='move',change='inline') if 0 else None
e('140556EB0','Record_140561960','''#include <memory>
#include <functional>
struct Record_140561960
{
    void* pFirst;                                   // 0x00
    @0@  // 0x08, the deleter, then the pointer
    void* aData[3];                                 // 0x18
    @1@
};
''',[['std::unique_ptr<void, void (*)(void*)> tOwned;'],['','Record_140561960(Record_140561960&& t) : pFirst(t.pFirst), tOwned(std::move(t.tOwned)) { aData[0] = t.aData[0]; aData[1] = t.aData[1]; aData[2] = t.aData[2]; }']],Ps=PA,arg='m',umove=('140561960',3),copyr='move',change='inline')
e('140548110','Element_14054CCB0','''#include <xmmintrin.h>
struct Vector4 { __m128 v; @0@ };
struct Row2 { __m128 a, b; };
struct Element_14054CCB0
{
    @1@
    @2@
};
''',[['','Vector4() {}','Vector4() : v(_mm_setzero_ps()) {} Vector4(const Vector4& t) : v(t.v) {}'],['Vector4 a, b, c, d, e, f;','Row2 a, b, c;','Vector4 a[6];','__m128 a, b, c, d, e, f;'],['','Element_14054CCB0() {} Element_14054CCB0(const Element_14054CCB0& t) = default;','int nDummy() const { return 0; } Element_14054CCB0(const Element_14054CCB0&) = default; Element_14054CCB0& operator=(const Element_14054CCB0&);']],Ps=PA,arg='c',umove='inline',copyr='inline',change='14054CCB0')
e('140547ED0','Record_14054CC40','''extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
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
struct Record_14054CC40
{
    void* pFirst;                // 0x00
    WeakRef tOwner;              // 0x08
    Vector3 tPosition;           // 0x18
    Quaternion tRotation;        // 0x24
};
''',[['']],Ps=PA,arg='m',umove='14054CC40',copyr='loop',change='inline')
e('140547A50','Record_14054CB20',ip(D57.call('this','&tOther')).replace('template <int',''+Fn('140510310').decl()+'template <int',1)+'''struct Record_14054CB20
{
    InPlaceArray<0x40, 4> tItems;   // 0x00
    int nValue;                     // 0x58
    void* pValue;                   // 0x60

    Record_14054CB20(const Record_14054CB20& tOther);
    Record_14054CB20(Record_14054CB20&& tOther) @0@ {}
    ~Record_14054CB20();
};
''',[[': tItems(static_cast<InPlaceArray<0x40, 4>&&>(tOther.tItems)), nValue(tOther.nValue), pValue(tOther.pValue)']],Ps=PA,arg='m',umove='14054CB20',copyr='loop',change='inline',drange='140528A90',construct=('1404E9F00','c'))
e('1405478C0','Record_140551CD0',ip('sub_0000000140172CA0(reinterpret_cast<Array_140172CA0*>(this), reinterpret_cast<Array_140172CA0*>(&tOther))').replace('// An array','struct Array_140172CA0;\nvoid sub_0000000140172CA0(Array_140172CA0* pThis, Array_140172CA0* pOther);   // 0x0000000140172CA0\n// An array',1)+'''struct Material_1408874B0
{
    void* aData[0x70 / 8];

    Material_1408874B0(Material_1408874B0&& tOther);   // 0x00000001408874B0
    ~Material_1408874B0();
};
struct Record_140551CD0
{
    int nValue;                       // 0x00
    Material_1408874B0 tMaterial;     // 0x08
    InPlaceArray<0x1C0, 4> tItems;    // 0x78

    Record_140551CD0(Record_140551CD0&&) = default;
};
''',[['']],Ps=PA,arg='m',umove=('140551CD0',3),copyr='move',change='14054CA80')
