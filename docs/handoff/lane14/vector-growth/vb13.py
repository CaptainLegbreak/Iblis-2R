exec(open('/home/claude/s/vb12.py').read().split("if __name__=='__main__':\n    e('1407C9090'")[0])
V3='struct Vector3 { float x, y, z; };\n'
CR=REFS.replace('    ~CountedRef();\n','')
def plain(E,body,ex=''): return 'struct %s\n{\n%s%s};\n'%(E,body,ex)
UC=lambda E:'    %s() {}\n    %s(const %s&) = default;\n'%(E,E,E)
S4=Fn('1404883D0').decl()+'''struct Text
{
    void* aData[0x98 / 8];
    Text(const Text& tOther) { %s; }
};
'''%Fn('1404883D0').call('this','&tOther')
if __name__=='__main__':
    e('140854FF0','Element_14084E4D0',plain('Element_14084E4D0','    float a[40];\n'),[['']],Ps=['nnn'],arg='c',eb=1,void=True,umove=('14084E4D0',3),copyr='move',change='140846450')
    e('140898990','Record_140898990',CR+'struct Resource_1408AAD30 { void Release(); };   // 0x00000001408AAD30\n'+V3+plain('Record_140898990','''    int nFirst;           // 0x00
    Vector3 tValue;       // 0x04
    int nSecond;          // 0x10
    CountedRef tOwner;    // 0x18
'''+cm('Record_140898990')+'''    ~Record_140898990() { if (tOwner.p) reinterpret_cast<Resource_1408AAD30*>(tOwner.p)->Release(); }
'''),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline')
    e('140898BE0','Record_140898BE0',REFS.replace('    virtual void DeleteThis();','    virtual void Slot1();\n    virtual void Slot2();\n    virtual void DeleteThis();').replace('    bool IncrefNz()','''    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
    bool IncrefNz()''')+WEAK.replace('t.pRefCount = nullptr; }\n','''t.pRefCount = nullptr; }
    ~WeakRef()
    {
        if (pRefCount)
            pRefCount->ReleaseWeak();
    }
''')+plain('Record_140898BE0','    WeakRef tOwner;    // 0x00\n    bool bValue;       // 0x10\n'),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline')
    e('140899130','Element_140846CF0',plain('Element_140846CF0','    @0@\n    @1@\n'),[['void* a[13];','struct M { float m[16]; } a; float b[8]; void* p;','struct M { float m[24]; } a; void* p;'],[UC('Element_140846CF0')]],Ps=['nnn'],arg='c',eb=1,umove='inline',copyr='loop',change='140846CF0')
    e('1408993D0','Element_140846BE0',plain('Element_140846BE0','''    int n00 = 0;
    int n04 = 0;
    int n08 = 0;
    float f0C = 191.0f;
    float f10 = 191.0f;
    float f14 = 191.0f;
    float f18 = 191.0f;
    float f1C = 1.0f;
    float f20 = 4.0f;
    int n24 = -1;
    int n28 = -1;
    int n2C = 0;
    unsigned int nEntity = 0xFFFFF;    // 0x30
    int n34 = 1;
'''),[['']],Ps=['nnn'],arg='n',umove='inline',copyr='loop',change='140846BE0')
    e('140899910','Record_140899910',REFS.replace('    ~SharedRef();\n','')+SA+V3+IAF+STR.split('    ~Inner')[0]+'};\n'+'''struct Object_140533370 { void* a[0x160 / 8]; ~Object_140533370(); };   // 0x0000000140533370
struct Block { float a[4]; };
struct Record_140899910
{
    Vector3 tFirst;            // 0x000
    Vector3 tSecond;           // 0x00C
    String_14025D300 tPath;    // 0x018
    int nFirst;                // 0x0D0
    SharedRef tObject;         // 0x0D8
    Inner_1404B0A80 tName;     // 0x0E8
    Block tBlock;              // 0x140
    int nSecond;               // 0x150
    int nThird;                // 0x154
    bool bValue;               // 0x158
    Record_140899910(const Record_140899910&) = default;
    Record_140899910(Record_140899910&&);
    ~Record_140899910() { reinterpret_cast<Object_140533370*>(this)->~Object_140533370(); }
};
''',[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline',construct=('1405332A0','m',2))
    e('140899BE0','Record_140899BE0',S4+V3+'''struct Block { float a[8]; };
struct Record_140899BE0
{
    Block tBlock;       // 0x00
    void* pValue;       // 0x20
    Text tText;         // 0x28
    Vector3 tFirst;     // 0xC0
    Vector3 tSecond;    // 0xCC
    int nValue;         // 0xD8
    Record_140899BE0(const Record_140899BE0&) = default;
    Record_140899BE0(Record_140899BE0&&);
    ~Record_140899BE0();
};
''',[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline',drange='1405483D0',construct=('140533A60','m',2))
    e('140899E60','Record_140899E60',S4+'''struct Block { float a[8]; };
struct Record_140899E60
{
    Block tBlock;       // 0x00
    void* pValue;       // 0x20
    Text tText;         // 0x28
    int nFirst;         // 0xC0
    int nSecond;        // 0xC4
    int nThird;         // 0xC8
    int nFourth;        // 0xCC
    bool bValue;        // 0xD0
    Record_140899E60(const Record_140899E60&) = default;
    Record_140899E60(Record_140899E60&&);
    ~Record_140899E60();
};
''',[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline',drange='140548430',construct=('140533B80','m',2))
    M=Fn('140534BD0',('void',['Array_140534BD0*','Array_140534BD0*'])); D5=Fn('140534B50')
    e('1408B7C60','SmallArray_1408B7F70',REFS+WEAK+('' if M.ok else 'struct Array_140534BD0;\n')+M.decl()+D5.decl()+arr('',M.call('this','&tOther'))+'''struct Tail { float a[10]; };
struct Item { WeakRef tOwner; int nValue; bool bFirst; bool bSecond; Tail tTail; };
struct SmallArray_1408B7F70
{
    InPlaceArray<Item, 16> tItems;   // 0x00
%s    ~SmallArray_1408B7F70() { %s; }
};
'''%(cm('SmallArray_1408B7F70'),D5.call('this')),[NO]*7+[BEST]+D3,Ps=['nnn'],arg='m',umove='1408B7F70',copyr='loop',change='inline')
    e('140847660','Element_14054CCB0','#include <xmmintrin.h>\n'+V3+'''extern const Vector3 g_0000000141579DD0;   // 0x0000000141579DD0
struct Element_14054CCB0
{
    __m128 a, b, c;                          // 0x00
    unsigned int nEntity@0@;       // 0x30
    int n34@1@;
    char _pad38[8];
    float f40@2@;                        // 0x40
    int n44@1@;
    int n48@5@;
    Vector3 tScale@3@;    // 0x4C
    @4@
    Element_14054CCB0(const Element_14054CCB0&) = default;
};
''',[['',' = 0xFFFFF'],['',' = 1'],['',' = 1.5f'],['',' = g_0000000141579DD0'],['Element_14054CCB0() {}','Element_14054CCB0() { tScale = g_0000000141579DD0; nEntity = 0xFFFFF; n34 = 1; f40 = 1.5f; n44 = 1; n48 = 0; }','Element_14054CCB0() { nEntity = 0xFFFFF; n34 = 1; f40 = 1.5f; n44 = 1; n48 = 0; tScale = g_0000000141579DD0; }','Element_14054CCB0() : tScale(g_0000000141579DD0) { nEntity = 0xFFFFF; n34 = 1; f40 = 1.5f; n44 = 1; n48 = 0; }'],['',' = 0']],Ps=['nnn'],arg='n',umove='inline',copyr='loop',change='14054CCB0')
