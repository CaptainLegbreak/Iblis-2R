exec(open('/home/claude/s/vb12.py').read().split("if __name__=='__main__':\n    e('14083A250'")[0])
V3='struct Vector3 { float x, y, z; };\n'
CR=REFS.replace('    ~CountedRef();\n','')
def plain(E,body,ex=''): return 'struct %s\n{\n%s%s};\n'%(E,body,ex)
UC=lambda E:'    %s() {}\n    %s(const %s&) = default;\n'%(E,E,E)
S4=Fn('1404D4AF0').decl()+'''struct Text
{
    void* aData[0x98 / 8];
    Text(const Text& tOther) { %s; }
};
'''%Fn('1404D4AF0').call('this','&tOther')
if __name__=='__main__':
    e('1408C64F0','Element_1408BF9D0',plain('Element_1408BF9D0','    float a[40];\n'),[['']],Ps=['nnn'],arg='c',eb=1,void=True,umove=('1408BF9D0',3),copyr='move',change='1408B78D0')
    e('140909FB0','Record_140909FB0',CR+'struct Resource_14091C340 { void Release(); };   // 0x000000014091C340\n'+V3+plain('Record_140909FB0','''    int nFirst;           // 0x00
    Vector3 tValue;       // 0x04
    int nSecond;          // 0x10
    CountedRef tOwner;    // 0x18
'''+cm('Record_140909FB0')+'''    ~Record_140909FB0() { if (tOwner.p) reinterpret_cast<Resource_14091C340*>(tOwner.p)->Release(); }
'''),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline')
    e('14090A200','Record_14090A200',REFS.replace('    virtual void DeleteThis();','    virtual void Slot1();\n    virtual void Slot2();\n    virtual void DeleteThis();').replace('    bool IncrefNz()','''    void ReleaseWeak()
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
''')+plain('Record_14090A200','    WeakRef tOwner;    // 0x00\n    bool bValue;       // 0x10\n'),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline')
    e('14090A750','Element_1408B81F0',plain('Element_1408B81F0','    @0@\n    @1@\n'),[['void* a[13];','struct M { float m[16]; } a; float b[8]; void* p;','struct M { float m[24]; } a; void* p;'],[UC('Element_1408B81F0')]],Ps=['nnn'],arg='c',eb=1,umove='inline',copyr='loop',change='1408B81F0')
    e('14090A9F0','Element_1408B80E0',plain('Element_1408B80E0','''    int n00 = 0;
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
'''),[['']],Ps=['nnn'],arg='n',umove='inline',copyr='loop',change='1408B80E0')
    e('14090AF30','Record_14090AF30',REFS.replace('    ~SharedRef();\n','')+SA+V3+IAF+STR.split('    ~Inner')[0]+'};\n'+'''struct Object_1405A1CA0 { void* a[0x160 / 8]; ~Object_1405A1CA0(); };   // 0x00000001405A1CA0
struct Block { float a[4]; };
struct Record_14090AF30
{
    Vector3 tFirst;            // 0x000
    Vector3 tSecond;           // 0x00C
    String_1402A5050 tPath;    // 0x018
    int nFirst;                // 0x0D0
    SharedRef tObject;         // 0x0D8
    Inner_14051EDB0 tName;     // 0x0E8
    Block tBlock;              // 0x140
    int nSecond;               // 0x150
    int nThird;                // 0x154
    bool bValue;               // 0x158
    Record_14090AF30(const Record_14090AF30&) = default;
    Record_14090AF30(Record_14090AF30&&);
    ~Record_14090AF30() { reinterpret_cast<Object_1405A1CA0*>(this)->~Object_1405A1CA0(); }
};
''',[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline',construct=('1405A1BD0','m',2))
    e('14090B200','Record_14090B200',S4+V3+'''struct Block { float a[8]; };
struct Record_14090B200
{
    Block tBlock;       // 0x00
    void* pValue;       // 0x20
    Text tText;         // 0x28
    Vector3 tFirst;     // 0xC0
    Vector3 tSecond;    // 0xCC
    int nValue;         // 0xD8
    Record_14090B200(const Record_14090B200&) = default;
    Record_14090B200(Record_14090B200&&);
    ~Record_14090B200();
};
''',[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline',drange='1405B6EA0',construct=('1405A2390','m',2))
    e('14090B480','Record_14090B480',S4+'''struct Block { float a[8]; };
struct Record_14090B480
{
    Block tBlock;       // 0x00
    void* pValue;       // 0x20
    Text tText;         // 0x28
    int nFirst;         // 0xC0
    int nSecond;        // 0xC4
    int nThird;         // 0xC8
    int nFourth;        // 0xCC
    bool bValue;        // 0xD0
    Record_14090B480(const Record_14090B480&) = default;
    Record_14090B480(Record_14090B480&&);
    ~Record_14090B480();
};
''',[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline',drange='1405B6F00',construct=('1405A24B0','m',2))
    M=Fn('1405A3500',('void',['Array_1405A3500*','Array_1405A3500*'])); D5=Fn('1405A3480')
    e('140929230','SmallArray_140929540',REFS+WEAK+('' if M.ok else 'struct Array_1405A3500;\n')+M.decl()+D5.decl()+arr('',M.call('this','&tOther'))+'''struct Tail { float a[10]; };
struct Item { WeakRef tOwner; int nValue; bool bFirst; bool bSecond; Tail tTail; };
struct SmallArray_140929540
{
    InPlaceArray<Item, 16> tItems;   // 0x00
%s    ~SmallArray_140929540() { %s; }
};
'''%(cm('SmallArray_140929540'),D5.call('this')),[NO]*7+[BEST]+D3,Ps=['nnn'],arg='m',umove='140929540',copyr='loop',change='inline')
    e('1408B8B60','Element_1405BB780','#include <xmmintrin.h>\n'+V3+'''extern const Vector3 g_000000014165BB70;   // 0x000000014165BB70
struct Element_1405BB780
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
    Element_1405BB780(const Element_1405BB780&) = default;
};
''',[['',' = 0xFFFFF'],['',' = 1'],['',' = 1.5f'],['',' = g_000000014165BB70'],['Element_1405BB780() {}','Element_1405BB780() { tScale = g_000000014165BB70; nEntity = 0xFFFFF; n34 = 1; f40 = 1.5f; n44 = 1; n48 = 0; }','Element_1405BB780() { nEntity = 0xFFFFF; n34 = 1; f40 = 1.5f; n44 = 1; n48 = 0; tScale = g_000000014165BB70; }','Element_1405BB780() : tScale(g_000000014165BB70) { nEntity = 0xFFFFF; n34 = 1; f40 = 1.5f; n44 = 1; n48 = 0; }'],['',' = 0']],Ps=['nnn'],arg='n',umove='inline',copyr='loop',change='1405BB780')
