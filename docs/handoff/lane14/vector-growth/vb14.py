exec(open('/home/claude/s/en.py').read()); A=set(sys.argv[1:])
def e(v,*a,**k):
    if not A or v in A: en(v,*a,**k)
ORIG=lib; EXTRA={}
def lib(E,**k):
    d,l=ORIG(E,**k); return d,EXTRA.get(E,'')+l if False else l.replace('template<> [[noreturn]] void',EXTRA.get(E,'')+'template<> [[noreturn]] void',1)
def con0(E,call): EXTRA[E]=EXTRA.get(E,'')+'template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<%s>>::construct<%s>(std::allocator<%s>& tAllocator, %s* const pWhere) { %s; }\n'%(E,E,E,E,call)
def con1(E,ty,call): EXTRA[E]=EXTRA.get(E,'')+''.join('template<> template<> __forceinline void std::_Normal_allocator_traits<std::allocator<%s>>::construct<%s, %s>(std::allocator<%s>& tAllocator, %s* const pWhere, %s tValue) { %s; }\n'%(E,E,a,E,E,b,call) for a,b in ty)
N3=['nullptr','this','(void*)this + 0']
con0('Object_14050E620','@4@')
con1('Object_14050E620',[('Object_14050E620&','Object_14050E620&'),('const Object_14050E620&','const Object_14050E620&')],'@5@')
e('1405959A0','Object_14050E620','''struct Settings_140595770;
void sub_0000000140595770(void* pUnused, Settings_140595770* pSettings);   // 0x0000000140595770
struct Object_140558FA0;
void sub_0000000140558FA0(void* pContext, Object_140558FA0* pThis, Object_140558FA0* pFrom);   // 0x0000000140558FA0
struct Object_14050E620
{
    void* aData[0x250 / 8];

    Object_14050E620() { sub_0000000140595770(@0@, reinterpret_cast<Settings_140595770*>(this)); }
    Object_14050E620(const Object_14050E620& tOther) { sub_0000000140558FA0(@1@, (Object_140558FA0*)this, (Object_140558FA0*)&tOther); }
    Object_14050E620(Object_14050E620&& tOther)@2@;   // 0x000000014050E620
    @3@
};
''',[['nullptr'],['nullptr'],['',' noexcept'],['','~Object_14050E620();','~Object_14050E620() {}'],['sub_0000000140595770(&tAllocator, reinterpret_cast<Settings_140595770*>(pWhere))','sub_0000000140595770(nullptr, reinterpret_cast<Settings_140595770*>(pWhere))'],['sub_0000000140558FA0(&tAllocator, (Object_140558FA0*)pWhere, (Object_140558FA0*)&tValue)','sub_0000000140558FA0(nullptr, (Object_140558FA0*)pWhere, (Object_140558FA0*)&tValue)']],copyr='loop',umove='inline',change='140562070',arg='n')
con0('Component_1404E5750','sub_000000014053ED70(@2@, reinterpret_cast<Transforms_14053ED70*>(pWhere))')
e('1404E5750','Component_1404E5750','''struct Transforms_14053ED70;
void sub_000000014053ED70(void* pUnused, Transforms_14053ED70* pOut);   // 0x000000014053ED70
struct alignas(16) Component_1404E5750
{
    unsigned char aData[0xD0];

    Component_1404E5750() { sub_000000014053ED70(@0@, reinterpret_cast<Transforms_14053ED70*>(this)); }
    @1@
};
''',[['nullptr','this'],['''Component_1404E5750(const Component_1404E5750&) = default;
    Component_1404E5750(Component_1404E5750&&) = default;
    Component_1404E5750& operator=(Component_1404E5750&&) = default;''','','~Component_1404E5750() {}'],['&tAllocator','nullptr','pWhere']],entt=1,sigh=True,mode='none',copyr='140551F90',umove='140551F90',change='14054CFC0')
e('14069E780','Component_14069E780','''struct Array_140686440;
void sub_0000000140686440(Array_140686440* pTo, Array_140686440* pFrom);   // 0x0000000140686440
struct Element_140685E70;
void sub_00000001406863A0(Element_140685E70* pElement);   // 0x00000001406863A0
struct Array_14069E780
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    void* pEnd;                             // 0x10

    Array_14069E780() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
    Array_14069E780(const Array_14069E780& tOther);
    Array_14069E780(Array_14069E780&& tOther)@0@ : @1@ { sub_0000000140686440(reinterpret_cast<Array_140686440*>(this), reinterpret_cast<Array_140686440*>(&tOther)); }
    Array_14069E780& operator=(Array_14069E780&& tOther);
    ~Array_14069E780() { sub_00000001406863A0(reinterpret_cast<Element_140685E70*>(this)); }
};
struct Component_14069E780
{
    Array_14069E780 tArray;                 // 0x00
    float fValue;                           // 0x18
@2@};
''',[['',' noexcept'],['pFirst(nullptr), pLast(nullptr), pEnd(nullptr)','Array_14069E780()'],['','    int nPad;\n','    Component_14069E780() = default;\n    Component_14069E780(Component_14069E780&&) = default;\n','    Component_14069E780() = default;\n    Component_14069E780(Component_14069E780&&) = default;\n    Component_14069E780& operator=(Component_14069E780&&) = default;\n    ~Component_14069E780() = default;\n']],Ps=['nnn','nnt'],entt=1,copyr='1406A0490',umove='1406A0600',change='1406A03F0')
