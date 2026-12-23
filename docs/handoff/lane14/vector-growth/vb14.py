exec(open('/home/claude/s/en.py').read()); A=set(sys.argv[1:])
def e(v,*a,**k):
    if not A or v in A: en(v,*a,**k)
ORIG=lib; EXTRA={}
def lib(E,**k):
    d,l=ORIG(E,**k); return d,EXTRA.get(E,'')+l if False else l.replace('template<> [[noreturn]] void',EXTRA.get(E,'')+'template<> [[noreturn]] void',1)
def con0(E,call): EXTRA[E]=EXTRA.get(E,'')+'template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<%s>>::construct<%s>(std::allocator<%s>& tAllocator, %s* const pWhere) { %s; }\n'%(E,E,E,E,call)
def con1(E,ty,call): EXTRA[E]=EXTRA.get(E,'')+''.join('template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<%s>>::construct<%s, %s>(std::allocator<%s>& tAllocator, %s* const pWhere, %s tValue) { %s; }\n'%(E,E,a,E,E,b,call) for a,b in ty)
N3=['nullptr','this','(void*)this + 0']
con0('Object_14057D030','@4@')
con1('Object_14057D030',[('Object_14057D030&','Object_14057D030&'),('const Object_14057D030&','const Object_14057D030&')],'@5@')
e('140604870','Object_14057D030','''struct Settings_140604640;
void sub_0000000140604640(void* pUnused, Settings_140604640* pSettings);   // 0x0000000140604640
struct Object_1405C7B50;
void sub_00000001405C7B50(void* pContext, Object_1405C7B50* pThis, Object_1405C7B50* pFrom);   // 0x00000001405C7B50
struct Object_14057D030
{
    void* aData[0x250 / 8];

    Object_14057D030() { sub_0000000140604640(@0@, reinterpret_cast<Settings_140604640*>(this)); }
    Object_14057D030(const Object_14057D030& tOther) { sub_00000001405C7B50(@1@, (Object_1405C7B50*)this, (Object_1405C7B50*)&tOther); }
    Object_14057D030(Object_14057D030&& tOther)@2@;   // 0x000000014057D030
    @3@
};
''',[['nullptr'],['nullptr'],['',' noexcept'],['','~Object_14057D030();','~Object_14057D030() {}'],['sub_0000000140604640(&tAllocator, reinterpret_cast<Settings_140604640*>(pWhere))','sub_0000000140604640(nullptr, reinterpret_cast<Settings_140604640*>(pWhere))'],['sub_00000001405C7B50(&tAllocator, (Object_1405C7B50*)pWhere, (Object_1405C7B50*)&tValue)','sub_00000001405C7B50(nullptr, (Object_1405C7B50*)pWhere, (Object_1405C7B50*)&tValue)']],copyr='loop',umove='inline',change='1405D0C20',arg='n')
con0('Component_140554000','sub_00000001405AD6A0(@2@, reinterpret_cast<Transforms_1405AD6A0*>(pWhere))')
e('140554000','Component_140554000','''struct Transforms_1405AD6A0;
void sub_00000001405AD6A0(void* pUnused, Transforms_1405AD6A0* pOut);   // 0x00000001405AD6A0
struct alignas(16) Component_140554000
{
    unsigned char aData[0xD0];

    Component_140554000() { sub_00000001405AD6A0(@0@, reinterpret_cast<Transforms_1405AD6A0*>(this)); }
    @1@
};
''',[['nullptr','this'],['''Component_140554000(const Component_140554000&) = default;
    Component_140554000(Component_140554000&&) = default;
    Component_140554000& operator=(Component_140554000&&) = default;''','','~Component_140554000() {}'],['&tAllocator','nullptr','pWhere']],entt=1,sigh=True,mode='none',copyr='1405C0A00',umove='1405C0A00',change='1405BBA90')
e('14070E480','Component_14070E480','''struct Array_1406F6070;
void sub_00000001406F6070(Array_1406F6070* pTo, Array_1406F6070* pFrom);   // 0x00000001406F6070
struct Element_1406F5AA0;
void sub_00000001406F5FD0(Element_1406F5AA0* pElement);   // 0x00000001406F5FD0
struct Array_14070E480
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    void* pEnd;                             // 0x10

    Array_14070E480() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
    Array_14070E480(const Array_14070E480& tOther);
    Array_14070E480(Array_14070E480&& tOther)@0@ : @1@ { sub_00000001406F6070(reinterpret_cast<Array_1406F6070*>(this), reinterpret_cast<Array_1406F6070*>(&tOther)); }
    Array_14070E480& operator=(Array_14070E480&& tOther);
    ~Array_14070E480() { sub_00000001406F5FD0(reinterpret_cast<Element_1406F5AA0*>(this)); }
};
struct Component_14070E480
{
    Array_14070E480 tArray;                 // 0x00
    float fValue;                           // 0x18
@2@};
''',[['',' noexcept'],['pFirst(nullptr), pLast(nullptr), pEnd(nullptr)','Array_14070E480()'],['','    int nPad;\n','    Component_14070E480() = default;\n    Component_14070E480(Component_14070E480&&) = default;\n','    Component_14070E480() = default;\n    Component_14070E480(Component_14070E480&&) = default;\n    Component_14070E480& operator=(Component_14070E480&&) = default;\n    ~Component_14070E480() = default;\n']],Ps=['nnn','nnt'],entt=1,copyr='140710190',umove='140710300',change='1407100F0')
