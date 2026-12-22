# python3 contrib/vecgen/elements.py <VA> (9 digits): element descriptions, one R(...) an array function; read README.md first
import sys,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); from vec2 import *
from trees import tgrp
sel=sys.argv[1:]
def R(va,*a,**k):
    if va in sel: run(va,*a,**k)
BOX='''struct Box_@
{
    void* pMemory;                          // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
%s
    __forceinline ~Box_@()
    {
        if (!bBorrowed)
        {
            void* const pOld = pMemory;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
'''
T80=BOX%'    char a18[0x10];                         // 0x18\n'+'''struct Item
{
    Box_@ tName;                            // 0x00
    Box_@ tText;                            // 0x28
    char a50[0x30];                         // 0x50
};
Item* sub_0000000140C21060(const Item* pFirst, const Item* pLast, Item* pTo);   // 0x0000000140C21060
'''
RD='makes room for at least this many elements, moving them into new storage'
R('140C20380','reserve',T80,RD,xmove='sub_0000000140C21060',align=8,al=['p','v'])
R('140D33590','reserve',T80,RD,xmove='sub_0000000140C21060',al=['p','v'])
R('14091AA30','reserve','''struct Item
{
    char a00[0x80];                         // 0x00

    Item(Item&& t);   // 0x000000014091A6D0
};
void sub_000000014091AF30(Item* pFirst, Item* pLast);   // 0x000000014091AF30
''',RD,xdtor='sub_000000014091AF30',mem='cea',align=8)
AD='adds an element at the end and gives it back'
SH='''struct Shared_@
{
    void* pObject;                          // 0x00
    void* pCount;                           // 0x08

    __forceinline Shared_@() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_@(Shared_@&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
};
struct Triple_@
{
    float x;
    float y;
    float z;
};
'''
R('140537E50','emplace','',AD,Ts={'a':SH+'''struct Item
{
    Shared_@ tOwner;                        // 0x00
    Triple_@ tFrom;                         // 0x10
    Triple_@ tTo;                           // 0x1C
};
void sub_00000001401B1C30(Item* pFirst, Item* pLast);   // 0x00000001401B1C30
''','b':SH+'''struct Item
{
    Shared_@ tOwner;                        // 0x00
    Triple_@ tFrom = {};                    // 0x10
    Triple_@ tTo = {};                      // 0x1C

    Item() {}
    Item(Item&& t) : tOwner(static_cast<Shared_@&&>(t.tOwner)), tFrom(t.tFrom), tTo(t.tTo) {}
};
void sub_00000001401B1C30(Item* pFirst, Item* pLast);   // 0x00000001401B1C30
'''},al=['p','v'],xdtor='sub_00000001401B1C30')
def strg(name,size,mv,cap=None,null=0,cp='',inl=1,at=None):
    # an owning text with room inside; mv = external move function (ctor when name is given in the tree)
    ini={None:'','0':'','c':'            nLength = 0;\n            pText = aText;\n'}[None]
    return '''struct %s
{
    char* pText;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aText[0x%X];                       // 0x18

%s    __forceinline ~%s()
    {
        if (!bBorrowed)
        {
            void* const pOld = pText;
            sub_0000000140BB4BD0()->Free(pOld);
%s        }
    }
};
'''%(name,size,mv,name,'            pText = nullptr;\n' if null else '')
R('1402C4830','reserve',strg('Text_@',0x3C0,'''    void sub_00000001402C71E0(Text_@* pOther);   // 0x00000001402C71E0
    __forceinline Text_@(Text_@&& t)
    {
        nLength = 0;
        pText = aText;
        *reinterpret_cast<unsigned long long*>(&pText + 2) = 0x800000000000000F;
        sub_00000001402C71E0(&t);
    }
''',null=1)+'''struct Item
{
    int n00;                                // 0x00
    Text_@ tText;                           // 0x08
};
''',RD,al=['p','v'])
LIST='''struct List_@
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    void %s(List_@* pOther);   // 0x%s
    __forceinline List_@() : pItems(nullptr), nCount(0), nRoom(0), bBorrowed(0) {}
    __forceinline List_@(List_@&& t) : List_@() { %s(&t); }
    __forceinline ~List_@()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140BB4BD0()->Free(pOld);
            pItems = nullptr;
        }
    }
};
'''
R('140978DF0','push','''struct Item
{
    int a00[3];                             // 0x00
};
''','appends a copy of an element, which may be one of the vector\'s own',mem='cea',align=1,plain=1,copy='new (pTo) Item(*p);')
R('140955EA0','emplace',LIST%('sub_000000014024D5D0','000000014024D5D0','sub_000000014024D5D0')+'''struct Item
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    bool b20;                               // 0x20
    List_@ tList;                           // 0x28
    bool b40;                               // 0x40
};
void sub_00000001408BF960(Item* pFirst, Item* pLast);   // 0x00000001408BF960
Item* sub_0000000140956050(Item* pTo, Item* pFrom);   // 0x0000000140956050
''','adds an element built from another at the end and gives it back',al=['p','v'],xdtor='sub_00000001408BF960',params='Item* pFrom',app='sub_0000000140956050(%s, pFrom);')
R('140907780','resize','''struct Item
{
    void* p00 = nullptr;                    // 0x00
    void* p08 = nullptr;                    // 0x08
};
extern "C" void* memmove(void* pTo, const void* pFrom, unsigned long long nSize);   // 0x00000001415714E0
''','sets the number of elements: drops the ones past it, or adds empty ones',mem='cea',align=4,plain=1,copy='new (pTo) Item(*p);',erase='''        Item* const pFirst = pData + nCount;
        Item* const pLast = pData + nSize;
        if (pFirst != pLast)
        {
            const long long nRest = pData + nSize - pLast;
            memmove(pFirst, pLast, nRest * sizeof(Item));
            nSize = pFirst + nRest - pData;
        }
''')
def text(name,size,cap,fn=None,ctor=None,null=0,order=0,z=1,mvini=0,copy=None):
    # text with its own room; fn = move function called on a raw object, ctor = move constructor's address, mvini = built empty before fn
    ini=['nLength = 0;','pText = aText;','*reinterpret_cast<unsigned long long*>(&pText + 2) = 0x%016X;'%(cap|1<<63)]
    L=ini; ini={10:[L[0],L[1],'*pText = 0;','nRoom = %d;'%cap,'bBorrowed = 1;'],11:[L[0],L[1],'aText[0] = 0;','nRoom = %d;'%cap,'bBorrowed = 1;'],12:[L[0],L[1],'nRoom = 15;','bBorrowed = 1;','aText[0] = 0;','nRoom = %d;'%cap],6:[L[0],L[1],'nRoom = 15;','bBorrowed = 1;','*pText = 0;','nRoom = %d;'%cap],7:[L[0],L[1],'nRoom = %d;'%cap,'bBorrowed = 1;','*pText = 0;'],8:[L[0],L[1],L[2],'*pText = 0;'],9:[L[0],L[1],'nRoom = 15;','bBorrowed = 1;','nRoom = %d;'%cap,'*pText = 0;'],4:L[:2]+['aText[0] = 0;',L[2]],5:[L[1],L[0],'aText[0] = 0;',L[2]],0:ini,1:[ini[1],ini[0],ini[2]],2:[ini[0],ini[1],'nRoom = %d;'%cap,'bBorrowed = 1;'],3:[ini[1],ini[0],'nRoom = %d;'%cap,'bBorrowed = 1;']}[order]
    if order>=6: z=0
    b=''.join('        %s\n'%x for x in ini)
    if fn: m='    void sub_%s(%s* pOther);   // 0x%s\n'%(fn,name,fn)+'    __forceinline %s(%s&& t)\n    {\n%s        sub_%s(&t);\n    }\n'%(name,name,b if mvini else '',fn)
    else: m='    %s(%s&& other);   // 0x%s\n'%(name,name,ctor)
    if copy: m+='    void sub_%s(const char* pFrom, unsigned long long nCount);   // 0x%s\n    __forceinline %s(const %s& t) { sub_%s(t.pText, t.nLength); }\n'%(copy,copy,name,name,copy)
    m='    __forceinline %s()\n    {\n%s%s    }\n'%(name,b,'        aText[0] = 0;\n' if z else '')+m
    return strg(name,size,m,null=null)
S5='0000000140'
IT='struct Item\n{\n%s};\n'
R('1405F5F60','push',strg('String_1402A5050',0xA0,'    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050\n'),'appends an element by moving it in; it may be one of the vector\'s own',nm='String_1402A5050',mv=1)
AE='adds an empty element at the end'
R('1410F7750','emplace','',AE,Ts={str(q):text('String_000000014005D060',16,15,ctor='000000014005D060',order=q)+IT%'''    int n00 = 0;                            // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    String_000000014005D060 tText;          // 0x10
''' for q in (0,2,6,7,8,10,11,12)},al=['p','v'])
R('140704800','emplace','',AE+' and gives it back',Ts={str(q):text('String_1402A5050',0xA0,0x9A,ctor='00000001402A5050',order=q)+IT%'''    int n00;                                // 0x00
    int n04;                                // 0x04
    String_1402A5050 tText;                 // 0x08
''' for q in (0,2,6,7,8,10,11,12)},al=['p','v'])
R('140C77100','emplace','',AE,Ts={str(q):text('String_1404D4C60',0x3D,0x3C,ctor='00000001404D4C60',order=q)+IT%'''    int n00;                                // 0x00
    int n04;                                // 0x04
    String_1404D4C60 tText;                 // 0x08
    void* p60;                              // 0x60
    int n68;                                // 0x68
    void* p70;                              // 0x70
''' for q in (0,2,6,7,8,10,11,12)},al=['p','v'],align=8)
def arr(third,q):
    o=['nCount = 0;','pItems = aRoom;','*reinterpret_cast<unsigned long long*>(&pItems + 2) = 0x8000000000000004;']
    o=[o,[o[1],o[0],o[2]],[o[1],o[2],o[0]]][q]
    return '''struct Slots_@
{
    void** pItems;                          // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom;               // 0x10, top bit: the room inside
    void* aRoom[4];                         // 0x18

    __forceinline Slots_@()
    {
%s    }
    __forceinline Slots_@(Slots_@&& t) { sub_0000000140918F70(&t); }
    void sub_0000000140918F70(Slots_@* pOther);   // 0x0000000140918F70
};
'''%''.join('        %s\n'%x for x in o)+IT%('''    int n00;                                // 0x00
    int n04;                                // 0x04
    %s
    Slots_@ tSlots;                         // 0x10
    int n48;                                // 0x48
'''%third)+'void sub_00000001408F5B10(Item* pFirst, Item* pLast);   // 0x00000001408F5B10\n'
for v,t in (('140918000','int n08;                                // 0x08'),('1409179A0','bool b08;                               // 0x08')):
    R(v,'emplace','',AE,Ts={str(q):arr(t,q) for q in (0,1,2)},mem='cea',align=8,xdtor='sub_00000001408F5B10')
R('14051E550','emplace','',AE,Ts={str(q):text('Text_@',0x20,0x1F,fn='0000000140237940',order=q)+IT%"""    int n00 = 0;                            // 0x00
    Text_@ tText;                           // 0x08

    Item() {}
    Item(Item&& t) : n00(t.n00), tText(static_cast<Text_@&&>(t.tText)) {}
""" for q in (0,6,7,8,9)},al=['p','v'])
R('140C77D30','emplace','',AE,Ts={str(q):text('String_1408E7980',0x11,0x10,ctor='00000001408E7980',order=q)+IT%'''    void* p00;                              // 0x00
    String_1408E7980 tFrom;                 // 0x08
    String_1408E7980 tTo;                   // 0x38
''' for q in (10,11,12,6,0)},al=['p','v'],align=8)
R('140182C50','push','''struct Item
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    __forceinline ~Item()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140BB4BD0()->Free(pOld);
            pItems = nullptr;
        }
    }
};
Item* sub_0000000140183E50(Item* pTo, const Item* pFrom);   // 0x0000000140183E50
''','appends a copy of an element, which may be one of the table\'s own',copy='sub_0000000140183E50(pTo, p);',app='sub_0000000140183E50(%s, &%s);',glob='141E148B0')
def grp(pre,mem,post='',names=None,singles=True,maxn=64):
    # mem = [(decl type,name,offset,kind)] kind: 'v' value, 'c' class with a move constructor; every contiguous grouping into small structs
    out={}; n=len(mem)
    for bits in range(1<<(n-1)):
        gs=[[mem[0]]]
        for i in range(1,n):
            if bits>>(i-1)&1: gs[-1].append(mem[i])
            else: gs.append([mem[i]])
        s=pre; flds=''
        for g in gs:
            if len(g)==1: flds+='    %-40s// 0x%02X\n'%('%s %s;'%(g[0][0],g[0][1]),g[0][2])
            else:
                nm='Part%X_@'%g[0][2]; o=g[0][2]
                s+='struct %s\n{\n'%nm+''.join('    %-40s// 0x%02X\n'%('%s %s;'%(m[0],m[1]),m[2]-o) for m in g)
                s+='\n    __forceinline %s(%s&& t) : '%(nm,nm)+', '.join('%s(%s)'%(m[1],'t.'+m[1] if m[3]=='v' else 'static_cast<%s&&>(t.%s)'%(m[0],m[1])) for m in g)+' {}\n};\n'
                flds+='    %-40s// 0x%02X\n'%('%s t%02X;'%(nm,o),o)
        out['%x'%bits]=s+'struct Item\n{\n'+flds+'};\n'+post
        if len(out)>=maxn: break
    return out
R('14070DD80','reserve','',RD,Ts=grp(strg('String_1402A5050',0xA0,'    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050\n')+'''struct Four_@
{
    float a[4];
};
''',[('String_1402A5050','tName',0,'c'),('int','nB8',0xB8,'v'),('Four_@','tBC',0xBC,'v'),('int','nCC',0xCC,'v')]),al=['p','v'])
R('140105200','reserve','',RD,Ts={**{a+b:LIST%('sub_0000000140105830','0000000140105830','sub_0000000140105830')+c+d for (a,c) in (('m','struct Item\n{\n    int n00;                                // 0x00\n    List_@ tList;                           // 0x08\n'),) for b,d in (('0','};\n'),('1','\n    __forceinline Item(Item&& t) : n00(t.n00), tList(static_cast<List_@&&>(t.tList)) {}\n};\n'),('2','\n    __forceinline Item(Item&& t) : n00(t.n00), tList(static_cast<List_@&&>(t.tList)) {}\n    __forceinline ~Item() {}\n};\n'),('3','\n    __forceinline Item(Item&& t) : n00(t.n00) { tList.sub_0000000140105830(&t.tList); }\n};\n'))}},al=['p','v'],glob='141E12208')
GA='opens a gap for one element at a place in the array, growing the storage when it is full'
def asg(fn): return LIST%(fn,fn[4:],fn)
def LA(fn): 
    return (LIST%(fn,fn[4:],fn)).rstrip()[:-2]+'''    __forceinline List_@& operator=(List_@&& t)
    {
        if (this != &t)
        {
            if (!bBorrowed)
            {
                void* const pOld = pItems;
                sub_0000000140BB4BD0()->Free(pOld);
                pItems = nullptr;
            }
            %s(&t);
        }
        return *this;
    }
};
'''%fn
def rng(c,d): return 'Item* sub_%s(Item* pFirst, Item* pLast, Item* pTo);   // 0x%s\nvoid sub_%s(Item* pFirst, Item* pLast);   // 0x%s\n'%(c,c,d,d)
R('140339390','gap',LA('sub_000000014024D5D0')+"""struct Part_@
{
    List_@ tList;                           // 0x00
    void* a18[3];                           // 0x18
    int n30;                                // 0x30

    __forceinline Part_@& operator=(Part_@&& t)
    {
        tList = static_cast<List_@&&>(t.tList);
        n30 = t.n30;
        return *this;
    }
};
struct Item
{
    int n00;                                // 0x00
    Part_@ tPart;                           // 0x08
};
"""+rng('00000001403397B0','0000000140087250'),GA,xmove='sub_00000001403397B0',xdtor='sub_0000000140087250',al=['p','v'])
R('1409ABD60','gap',GET.replace('_@','_@')+LA('sub_00000001401EBDB0')+'''struct Item
{
    int n00;                                // 0x00
    List_@ tList;                           // 0x08

    __forceinline Item& operator=(Item&& t)
    {
        n00 = t.n00;
        tList = static_cast<List_@&&>(t.tList);
        return *this;
    }
};
'''+rng('00000001409AC360','0000000140979C10'),GA,xmove='sub_00000001409AC360',xdtor='sub_0000000140979C10',mem='cea',align=8)
R('1408F83A0','gap','''struct Part_@
{
    void* a00[11];

    Part_@& sub_000000014057F740(Part_@& t);   // 0x000000014057F740
};
struct Item
{
    int n00;                                // 0x00
    Part_@ tPart;                           // 0x08

    __forceinline Item& operator=(Item&& t)
    {
        n00 = t.n00;
        tPart.sub_000000014057F740(t.tPart);
        return *this;
    }
};
'''+rng('00000001408F85B0','00000001408F8320'),GA,xmove='sub_00000001408F85B0',xdtor='sub_00000001408F8320',al=['p','v'])
R('140847210','gap','''struct Item
{
    void* a00[8];                           // 0x00
};
Item* sub_0000000140847160(Item* pTo, const Item* pFrom);   // 0x0000000140847160
'''+rng('0000000140847960','0000000140847010'),GA,xmove='sub_0000000140847960',xdtor='sub_0000000140847010',al=['p','v'],glob='141E4B1F8',assign='sub_0000000140847160(--pTo, --pLast);')
SZ='sets the number of elements: drops the ones past it, or adds empty ones'
ILIST='''struct List_@
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom;               // 0x10, top bit: the room inside
    %s

    void %s(List_@* pOther);   // 0x%s
    __forceinline List_@()%s
    {
%s    }
    __forceinline List_@(List_@&& t)%s { %s(&t); }
%s};
'''
def il(room,cap,fn,o=0,dt=1,ini='',dele=1):
    q=['        nCount = 0;\n','        pItems = aRoom;\n','        nRoom = 0x%016X;\n'%(cap|1<<63)]; q=[q,[q[1],q[0],q[2]],[q[1],q[2],q[0]]][o]
    d='''    __forceinline ~List_@()
    {
        if (static_cast<long long>(nRoom) >= 0)
        {
            void* const pOld = pItems;
            sub_0000000140BB4BD0()->Free(pOld);
            pItems = nullptr;
        }
    }
''' if dt else ''
    return ILIST%(room,fn,fn[4:],ini,''.join(q),' : List_@()' if dele else '',fn,d)
R('1402EBE30','resize','',SZ,Ts={str(o):il('int aRoom[0x96];                        // 0x18',0x96,'sub_000000014024D5D0',o)+'struct Item\n{\n    List_@ tList;                           // 0x00\n\n    Item() {}\n    Item(Item&& t) : tList(static_cast<List_@&&>(t.tList)) {}\n};\n' for o in (0,1)},al=['p','v'])
R('140907390','resize','',SZ,Ts={str(o):il('void* aRoom[16];                        // 0x18',8,'sub_00000001405C10E0',o,dt=0)+'struct Item\n{\n    List_@ tList;                           // 0x00\n};\nvoid sub_00000001405B7240(Item* pFirst, Item* pLast);   // 0x00000001405B7240\n' for o in (0,1)},mem='cea',align=8,xdtor='sub_00000001405B7240')
P38='''struct Part_@
{
    void* a00[7];

    void sub_0000000140088E90(Part_@& t);   // 0x0000000140088E90
    __forceinline Part_@& operator=(Part_@&& t) { sub_0000000140088E90(t); return *this; }
};
'''
def P3(k):
    op={'a':'','b':'\n    __forceinline Parts_@& operator=(Parts_@&& t)\n    {\n        for (int i = 0; i < 3; ++i)\n            a[i] = static_cast<Part_@&&>(t.a[i]);\n        return *this;\n    }\n',
     'c':'\n    __forceinline Parts_@& operator=(Parts_@&& t)\n    {\n        for (Part_@ *p = a, *q = t.a; p != a + 3; ++p, ++q)\n            *p = static_cast<Part_@&&>(*q);\n        return *this;\n    }\n'}[k]
    return P38+'struct Parts_@\n{\n    Part_@ a[3];                            // 0x00\n'+op+'};\nstruct Item\n{\n    int n00;                                // 0x00\n    Parts_@ tParts;                         // 0x08\n};\n'+rng('000000014051ED10','000000014051E4F0')
R('14051E800','gap','',GA,Ts={k:P3(k) for k in 'abc'},xmove='sub_000000014051ED10',xdtor='sub_000000014051E4F0',al=['p','v'])
TRI='struct Triple_@\n{\n    float x;\n    float y;\n    float z;\n};\n'
L3='''struct List_@
{
    void* pFirst;                           // 0x00
    void* pLast;                            // 0x08
    void* pEnd;                             // 0x10

%s};
'''
V3='''struct Table_@
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom;               // 0x10

    void sub_0000000140980C50(Table_@* pOther);   // 0x0000000140980C50
    __forceinline Table_@() : pItems(nullptr), nCount(0), nRoom(0) {}
    __forceinline Table_@(Table_@&& t) : pItems(nullptr), nCount(0), nRoom(0) { sub_0000000140980C50(&t); }
};
'''
MV3={'a':'    __forceinline List_@(List_@&& t) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)\n    {\n        pFirst = t.pFirst;\n        pLast = t.pLast;\n        pEnd = t.pEnd;\n        t.pFirst = nullptr;\n        t.pLast = nullptr;\n        t.pEnd = nullptr;\n    }\n',
}
def i993(k,b):
    tail='''struct Set_@
{
    unsigned long long nKind;               // 0x00
    void* a08[4];                           // 0x08

    __forceinline Set_@() : nKind(1) {}
    __forceinline Set_@(Set_@&&) : nKind(1) {}
};
'''
    return L3%MV3['a']+V3+TRI+tail+'''struct Item
{
    void* pOwner;                           // 0x00
    List_@ tList;                           // 0x08
    Triple_@ t20;                           // 0x20
    Table_@ tFirst;                         // 0x30
    Table_@ tSecond;                        // 0x48
    Triple_@ t60;                           // 0x60
    bool b6C;                               // 0x6C
    bool b6D;                               // 0x6D
    int n70;                                // 0x70
    int n74;                                // 0x74
    int n78;                                // 0x78
    Set_@ tSet;                             // 0x80
    bool bA8;                               // 0xA8

    Item(Item&& t) : pOwner(t.pOwner), tList(static_cast<List_@&&>(t.tList)), t20(t.t20), tFirst(static_cast<Table_@&&>(t.tFirst)), tSecond(static_cast<Table_@&&>(t.tSecond)),
        t60(t.t60), b6C(t.b6C), b6D(t.b6D), n70(t.n70), n74(t.n74), n78(t.n78), tSet(static_cast<Set_@&&>(t.tSet)), bA8(t.bA8)
    {
        t.pOwner = nullptr;
    }
    void sub_0000000140855A40();   // 0x0000000140855A40
    __forceinline ~Item() { sub_0000000140855A40(); }
};
'''
R('140993320','reserve',i993(0,0),RD,al=['p','v'])
def i57(q,q2):
    return text('String_1407B9370',0x38,0x31,ctor='00000001407B9370',order=q)+text('Text_@',0x10,15,fn='000000014005D060',order=q2)+'''struct Extra_@
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    Text_@ tText;                           // 0x08
    void* a30[7];                           // 0x30
};
'''
R('1406C5010','emplace','',AE+' and gives it back',Ts={k:text('String_000000014005D060',16,15,ctor='000000014005D060').replace('    String_000000014005D060(String','''    void sub_000000014005CDA0(const char* pFrom, unsigned long long nCount);   // 0x000000014005CDA0
    __forceinline String_000000014005D060(const View_@& t) { sub_000000014005CDA0(t.pText, t.nLength); }
    __forceinline String_000000014005D060(const String_000000014005D060& t) { sub_000000014005CDA0(t.pText, t.nLength); }
    String_000000014005D060(String''',1).replace('struct String','struct View_@\n{\n    const char* pText;                      // 0x00\n    unsigned long long nLength;             // 0x08\n};\nstruct String',1)+IT%('''    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    String_000000014005D060 tText;          // 0x10
'''+c) for k,c in {'a':'''
    Item(Item&& t) = default;
    __forceinline Item(int a, int b, int c, const String_000000014005D060& t) : n00(a), n04(b), n08(c), tText(t) {}
''','b':'''
    Item(Item&& t) = default;
    __forceinline Item(const int& a, const int& b, const int& c, String_000000014005D060 t) : n00(a), n04(b), n08(c), tText(t) {}
''','c':'''
    Item(Item&& t) = default;
    __forceinline Item(int a, int b, int c, String_000000014005D060 t) : n00(a), n04(b), n08(c), tText(t) {}
'''}.items()},al=['p','v'],params='const int& a, const int& b, const int& c, const View_1406C5010& tName',app='new (%s) Item(a, b, c, tName);')
PU='appends a copy of an element, which may be one of the vector\'s own'
def e77(q):
    f={'a':('Triple_@ tBC;                           // 0xBC\n    Pair_@ tC8;                             // 0xC8',),'b':('Pair_@ tBC;                             // 0xBC\n    Pair_@ tC4;                             // 0xC4\n    float rCC;                              // 0xCC',),
       'c':('Five_@ tBC;                             // 0xBC',),'d':('Pair_@ tBC;                             // 0xBC\n    Triple_@ tC4;                           // 0xC4',),'e':('Box2_@ tBC;                             // 0xBC\n    float rCC;                              // 0xCC',),'f':('Box3_@ tBC;                             // 0xBC',)}[q][0]
    return text('String_1402A5050',0xA0,0x9A,ctor='00000001402A5050').replace('    String_1402A5050(String','''    void sub_0000000140111C30(const String_1402A5050* pFrom);   // 0x0000000140111C30
    __forceinline String_1402A5050(const String_1402A5050& t) { sub_0000000140111C30(&t); }
    String_1402A5050(String''',1)+TRI+'struct Pair_@\n{\n    float x;\n    float y;\n};\nstruct Five_@\n{\n    float a[5];\n};\nstruct Box2_@\n{\n    Pair_@ a;\n    Pair_@ b;\n};\nstruct Box3_@\n{\n    Pair_@ a;\n    Pair_@ b;\n    float c;\n};\n'+IT%('''    String_1402A5050 tText;                 // 0x00
    int nB8;                                // 0xB8
    '''+f+'\n')
R('1408E7700','push','',PU,Ts={k:e77(k) for k in 'abcdef'},al=['p','v'])
R('1405BBF10','push','',PU,Ts={k:text('String_1402A5050',0xA0,0x9A,ctor='00000001402A5050')+TRI+'''struct Pair_@
{
    float x;
    float y;
};
struct IntPair_@
{
    int x;
    int y;
};
struct Frame_@
{
    float a[4][4];
};
struct Owner_@
{
    void* pObject;                          // 0x00

    __forceinline Owner_@(Owner_@&& t) : pObject(t.pObject) { t.pObject = nullptr; }
};
struct Item
{
    Owner_@ tOwner;                         // 0x00
    int n08;                                // 0x08
    %s
    String_1402A5050 tText;                 // 0x18
    Frame_@ tFrame;                         // 0xD0
    bool b110;                              // 0x110
    Triple_@ t114;                          // 0x114
    Triple_@ t120;                          // 0x120

    Item(const Item& t);   // 0x00000001405976D0
    Item(Item&& t) = default;
};
void sub_0000000140548120(Item* pFirst, Item* pLast);   // 0x0000000140548120
'''%c for k,c in {'a':'Pair_@ t0C;                             // 0x0C','b':'IntPair_@ t0C;                          // 0x0C','c':'char a0C[8];                            // 0x0C'}.items()},al=['p','v'],xdtor='sub_0000000140548120',one=[1,0])
def i993b(k):
    s=i993(0,0); a=s.index('struct List_@'); b=s.index('struct Table_@')
    L=(L3%'')if k in 'ab' else L3%MV3['a']
    if k=='c': L=L3%MV3['a']
    P={'a':'''    __forceinline Shape_@(Shape_@&& t) : tCorner(t.tCorner)
    {
        tList.pFirst = nullptr;
        tList.pLast = nullptr;
        tList.pEnd = nullptr;
        tList = t.tList;
        t.tList.pFirst = nullptr;
        t.tList.pLast = nullptr;
        t.tList.pEnd = nullptr;
    }
''','b':'''    __forceinline Shape_@(Shape_@&& t)
    {
        tList.pFirst = nullptr;
        tList.pLast = nullptr;
        tList.pEnd = nullptr;
        tList.pFirst = t.tList.pFirst;
        tList.pLast = t.tList.pLast;
        tList.pEnd = t.tList.pEnd;
        tCorner = t.tCorner;
        t.tList.pFirst = nullptr;
        t.tList.pLast = nullptr;
        t.tList.pEnd = nullptr;
    }
''','c':'','d':''}[k]
    if k=='d': L=L3%'''    __forceinline List_@() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
    __forceinline List_@(List_@&& t) : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
        void* a = t.pFirst;
        t.pFirst = pFirst;
        pFirst = a;
        a = t.pLast;
        t.pLast = pLast;
        pLast = a;
        a = t.pEnd;
        t.pEnd = pEnd;
        pEnd = a;
    }
'''
    s=s[:a]+TRI+L+'struct Shape_@\n{\n    List_@ tList;                           // 0x00\n    Triple_@ tCorner;                       // 0x18\n'+('\n'+P if P else '')+'};\n'+s[b:].replace(TRI,'',1)
    s=s.replace('    List_@ tList;                           // 0x08\n    Triple_@ t20;                           // 0x20\n','    Shape_@ tShape;                         // 0x08\n').replace('tList(static_cast<List_@&&>(t.tList)), t20(t.t20)','tShape(static_cast<Shape_@&&>(t.tShape))')
    return s
if '140993320' in sel: run('140993320','reserve','',RD,Ts={k:i993b(k) for k in 'abcd'},al=['p','v'])
def hsh(k):
    return '''struct Hash_@
{
    unsigned int nHash;                     // 0x00

    __forceinline Hash_@() : nHash(0x811C9DC5) {}
};
struct sub_00000001405554E0
{
    unsigned int nHash;                     // 0x00

    sub_00000001405554E0();   // 0x00000001405554E0
};
'''
def xt(q,name='Text_@',size=0x40,cap=0x3F):
    return text(name,size,cap,ctor='0000000000000000',order=q).replace('    %s(%s&& other);   // 0x0000000000000000\n'%(name,name),'').replace(re.search(r'\n    __forceinline ~.*?\n    }\n',text(name,size,cap,fn='x',order=q),re.S)[0],'')
import re
R('140907EC0','emplace','',AE+' and gives it back',Ts={'%d'%q:xt(q)+hsh(0)+IT%'''    Text_@ tFirst;                          // 0x00
    Text_@ tSecond;                         // 0x58
    Text_@ tThird;                          // 0xB0
    Hash_@ tHash;                           // 0x108
    sub_00000001405554E0 aHash[3];          // 0x10C
    Hash_@ tLast;                           // 0x118
    int n11C = 0;                           // 0x11C
    float r120 = 1.0f;                      // 0x120
    bool b124 = false;                      // 0x124
    bool b125 = false;                      // 0x125
    bool b126 = false;                      // 0x126
    long long n128 = -1;                    // 0x128
    int n130 = -1;                          // 0x130
''' +'''Item* sub_00000001405C0CF0(Item* pTo, Item* pFrom);   // 0x00000001405C0CF0
void sub_00000001405B72A0(Item* pFirst, Item* pLast);   // 0x00000001405B72A0
''' for q in (0,1,4,5,6,7,8,9,10,11,12)},al=['p','v'],xdtor='sub_00000001405B72A0',copy='sub_00000001405C0CF0(pTo, p);')
R('140C57D30','emplace','',AE+' and gives it back',Ts={'%d%d%d'%(q,z,w):(text('String_1407B9370',0x38,0x31,ctor='00000001407B9370',order=q)+xt(q if z else 8,'Text_@',16,15)+'''struct Extra_@
{
    int n00;                                // 0x00
    int n04 = 0;                            // 0x04
    Text_@ tText;                           // 0x08
    void* a30[5];                           // 0x30
    bool b58 = false;                       // 0x58
    void* p60;                              // 0x60
    bool b68 = false;                       // 0x68
    void* a70[36];                          // 0x70
    bool b190 = false;                      // 0x190
    int n194;                               // 0x194
    int n198;                               // 0x198
    bool b19C = false;                      // 0x19C

    Extra_@() = default;
    Extra_@(Extra_@&& t);   // 0x0000000140C0DD90
    __forceinline ~Extra_@() { sub_000000014008D240(this); }
};
'''.replace('struct Extra','struct Extra_@;\nvoid sub_000000014008D240(Extra_@* pThis);   // 0x000000014008D240\nstruct Extra',1)+IT%'''    String_1407B9370 tName;                 // 0x00
    Extra_@ tExtra;                         // 0x50
    void* p1F0;                             // 0x1F0
''').replace('int n04 = 0; ',['int n04 = 0; ','float n04 = 0.0f;','int n04;     '][w]).replace('Extra_@() = default;','Extra_@() = default;' if w<2 else '__forceinline Extra_@() { n04 = 0; }').replace('nLength = 0;','nLength = 0;') for q in (0,) for z in (0,) for w in (1,)},al=['p','v'],align=8)
def nodt(x): return re.sub(r'\n    __forceinline ~\w+@?\(\)\n    \{\n.*?\n    \}\n','\n',x,flags=re.S)
# 0xE8: two pointers and a word, a 0x3D text, a pointer, two 0x11 texts, a pointer and a word
R('1408FF370','emplace','',AE,Ts={'%d%d%d'%(q,w,o):il('void* aRoom[1];                         // 0x18',1,'sub_000000014024D5D0',o,dt=0,dele=w)+text('String_1408FF8A0',0x60,0x5F,ctor='00000001408FF8A0',order=q)+IT%'''    int n00 = 0;                            // 0x00
    int n04 = 0;                            // 0x04
    int n08 = 0;                            // 0x08
    int n0C = 0;                            // 0x0C
    void* p10 = nullptr;                    // 0x10
    void* p18 = nullptr;                    // 0x18
    void* p20 = nullptr;                    // 0x20
    void* p28 = nullptr;                    // 0x28
    void* p30 = nullptr;                    // 0x30
    List_@ tList;                           // 0x38
    String_1408FF8A0 tText;                 // 0x58
'''+'void sub_00000001408FF5D0(Item* pFirst, Item* pLast);   // 0x00000001408FF5D0\n' for q in (0,1,4,6,7,8,10,11,12) for w in (0,1) for o in (0,1,2)},al=['p','v'],xdtor='sub_00000001408FF5D0')
def gdef(D): return {k:re.sub(r'(\n    __forceinline (Part\w+@?)\(\2&&)',lambda m:'\n    __forceinline %s() = default;'%m[2]+m[1],v) for k,v in D.items()}
def g940(q,q2): return gdef(grp(nodt(text('String_1404D4C60',0x3D,0x3C,ctor='00000001404D4C60',order=q)+text('String_1408E7980',0x11,0x10,ctor='00000001408E7980',order=q2)),
 [('void*','p00',0,'v'),('void*','p08',8,'v'),('void*','p10',0x10,'v'),('String_1404D4C60','tName',0x18,'c'),('void*','p70',0x70,'v'),('String_1408E7980','tFrom',0x78,'c'),('String_1408E7980','tTo',0xA8,'c'),('void*','pD8 = nullptr',0xD8,'v'),('int','nE0 = 0',0xE0,'v')],post='',maxn=256))
def fx(s):
    s=re.sub(r'(\w+) = (nullptr|0)\(t\.\w+ = \w+\)',r'\1(t.\1)',s)
    return s.replace('    int nE0 = 0;                             // 0xE0\n','    int nE0 = 0;                            // 0xE0\n')
def ditem(s):
    a=s.rindex('struct Item\n'); return s[:a]+s[a:].replace('\n};','\n\n    Item() = default;\n    Item(Item&& t) = default;\n    void sub_0000000140C0B150();   // 0x0000000140C0B150\n    __forceinline ~Item() { sub_0000000140C0B150(); }\n};',1)
R('140C20940','emplace','',AE+' and gives it back',Ts={'%s_%d_%d'%(k,q,q2):ditem(fx(v)) for q,q2 in ((10,10),) for k,v in g940(q,q2).items()},al=['p'],align=8)
def ddt(D,fn,o=0): # element destructor through a member at offset o
    r={}
    for k,v in D.items():
        i=v.rindex('struct Item\n'); r[k]=v[:i]+v[i:].replace('\n};','\n\n    Item(Item&& t) = default;\n    __forceinline ~Item() { sub_%s(reinterpret_cast<void**>(this) + %d); }\n};'%(fn,o//8),1)
    return r
R('140705590','gap','',GA,Ts=ddt(tgrp("""struct Part_@
{
    void* a00[3];                           // 0x00

    Part_@(Part_@&& t);   // 0x0000000140705870
};
"""+nodt(text('String_1402A5050',0xA0,0x9A,ctor='00000001402A5050'))+"void sub_0000000140704D10(void* pItem);   // 0x0000000140704D10\n",
[('String_1402A5050','tText',0,'c'),('Part_@','tPart',0xB8,'c'),('bool','bD0',0xD0,'v')],post="""Item* sub_0000000140705EF0(const Item* pFirst, const Item* pLast, Item* pTo);   // 0x0000000140705EF0
void sub_0000000140705110(Item* pTo, Item* pFrom);   // 0x0000000140705110
"""),'0000000140704D10',0),xmove='sub_0000000140705EF0',al=['p','v'],els='new (pTo) Item(static_cast<Item&&>(*p));',assign='sub_0000000140705110(--pTo, --pLast);',gm=[0],home=1)
R('14053DAC0','gap','',GA,Ts=ddt(tgrp("""struct First_@
{
    void* a00[3];                           // 0x00

    First_@(First_@&& t);   // 0x000000014053A230
};
struct Second_@
{
    void* a00[3];                           // 0x00

    Second_@(Second_@&& t);   // 0x000000014053A110
};
void sub_000000014052A370(void* pOwner);   // 0x000000014052A370
""",[('void*','p00',0,'v'),('First_@','tFirst',8,'c'),('bool','b20',0x20,'v'),('Second_@','tSecond',0x28,'c'),('bool','b40',0x40,'v')],want=['0(12(34))'],post="""Item* sub_0000000140538340(Item* pFirst, Item* pLast, Item* pTo);   // 0x0000000140538340
void sub_0000000140539310(Item* pTo, Item* pFrom);   // 0x0000000140539310
"""),'000000014052A370',8),xmove='sub_0000000140538340',al=['p','v'],els='new (pTo) Item(static_cast<Item&&>(*p));',assign='sub_0000000140539310(--pTo, --pLast);',gm=[0],home=1)

def c57(): # nested forms of 140C57D30
    b=open('/tmp/vars/140C57D30/001_00000000000.cpp').read()
    a=b.index('struct String_1407B9370\n'); e=b.index('struct Item_140C57D30\n')
    return b[a:e].replace('140C57D30','@').replace('String_1407B9370','String_1407B9370').replace('*pText = 0;\n    }};','*pText = 0;\n    }\n};')
if '140C57D30_n' in sel: run('140C57D30','emplace','',AE+' and gives it back',Ts=tgrp(c57(),[('String_1407B9370','tName',0,'c'),('Extra_@','tExtra',0x50,'c'),('void*','p1F0',0x1F0,'v')],ctor=True),al=['p','v'],align=8)
I4=[('int','n00',0,'v'),('int','n04',4,'v'),('int','n08',8,'v'),('int','n0C',12,'v'),('void*','p10',16,'v')]
R('1406030C0','reserve','',RD,Ts=tgrp('',I4),al=['p','v'])
TW='struct Two_@\n{\n    %s x;\n    %s y;\n};\n'
R('140533D80','reserve','',RD,Ts={a+k:v for a,x in(('i',TW%('int','int')),('f',TW%('float','float'))) for d in (0,1) for k0,v in tgrp(x,[('Two_@','t00',0,'v'),('int','n08',8,'v')],default=d).items() for k in [k0+str(d)]}|{'t'+k+str(d):v for d in(0,1) for k,v in tgrp('',[('int','n00',0,'v'),('int','n04',4,'v'),('int','n08',8,'v')],default=d).items()},al=['p','v'])
R('140917B70','emplace','',AE,Ts={'a':'struct Item\n{\n    float x = 0;\n    float y = 0;\n};\n','b':'struct Item\n{\n    int x = 0;\n    int y = 0;\n};\n','c':'struct Item\n{\n    int x;\n    int y;\n};\n','d':'struct Item\n{\n    unsigned long long n = 0;\n};\n'},mem='cea',align=4,plain=1,copy='new (pTo) Item(*p);')
P4='struct Item\n{\n%s};\n'
R('140A5A260','emplace','',AE,Ts={'a':P4%'    void* p00 = nullptr;\n    void* p08 = nullptr;\n    void* p10 = nullptr;\n    void* p18 = nullptr;\n','b':P4%'    void* p00;\n    void* p08;\n    void* p10;\n    void* p18;\n',
 'c':P4%'    void* p18 = nullptr;\n    void* p00;\n','d':'struct Three_@\n{\n    void* p00 = nullptr;\n    void* p08 = nullptr;\n    void* p10 = nullptr;\n};\n'+P4%'    Three_@ t;\n    void* p18;\n\n    Item() : p18(nullptr) {}\n',
 'e':'struct Three_@\n{\n    void* p00;\n    void* p08;\n    void* p10;\n};\n'+P4%'    Three_@ t = {};\n    void* p18 = nullptr;\n','f':P4%'    void* p00;\n    void* p08;\n    void* p10;\n    void* p18;\n\n    __forceinline Item() { p18 = nullptr; p00 = nullptr; p08 = nullptr; p10 = nullptr; }\n    Item(const Item&) = default;\n'},plain=1,copy='new (pTo) Item(*p);',al=['p','v'])
R('14088CB40','emplace','',AE+' built from its three parts',Ts={'a':P4%'    unsigned char b00;\n    unsigned char b01;\n    int n04;\n\n    __forceinline Item(unsigned char a, unsigned char b, int c) : b00(a), b01(b), n04(c) {}\n','b':P4%'    unsigned char b00;\n    unsigned char b01;\n    int n04;\n\n    __forceinline Item(const unsigned char& a, const unsigned char& b, const int& c) : b00(a), b01(b), n04(c) {}\n',
 'c':P4%'    unsigned char b00;\n    unsigned char b01;\n    int n04;\n\n    __forceinline Item(unsigned char&& a, unsigned char&& b, int&& c) : b00(static_cast<unsigned char&&>(a)), b01(static_cast<unsigned char&&>(b)), n04(static_cast<int&&>(c)) {}\n'},plain=1,copy='new (pTo) Item(*p);',al=['p','v'],align=4,ret=0,params='const unsigned char& a, const unsigned char& b, const int& c',app='new (%s) Item(a, b, c);')
def ins(s,o=None):
    i=s.index('\n// 0x0000000'); m=re.search(r'\n// (0x\w+)\nvoid (Vector_\w+)::PushBack\((.*?)\)\n',s); V=m[2]; va=V[7:]
    s=s.replace(m[0],'\n__forceinline void %s::PushBack(%s)\n'%(V,m[3])).rstrip()+'''
// writes through to the end of a vector
struct Inserter_%s
{
    %s* pVector;             // 0x00

    Inserter_%s& operator=(%s);
};

// %s
Inserter_%s& Inserter_%s::operator=(%s)
{
    pVector->PushBack(tValue);
    return *this;
}
'''%(va,V,va,m[3],m[1],va,va,m[3])
    return s.replace('    void PushBack(','    __forceinline void PushBack(')
PP='struct Item\n{\n    void* p00;                              // 0x00\n};\n'
R('1409878A0','push','','writes through to the end of a vector',Ts={'a':PP},plain=1,copy='new (pTo) Item(*p);',al=['p','v'],xf=ins,one=[1,0,2])
R('1408FD270','emplace','',AE+' made from another and gives it back',Ts={k+a:v.replace('sub_X','sub_00000001408FDCB0').replace('0xX','0x00000001408FDCB0') for a,L in {
 'a':LIST%('sub_X','X','sub_X'),'b':il('','0','sub_00000001408FDCB0') if 0 else (LIST%('sub_X','X','sub_X')).replace('// 0xX','// 0xX')}.items() for k,v in tgrp(L.replace('// 0xX','// 0x00000001408FDCB0'),[('int','n00',0,'v'),('List_@','tList',8,'c')],post='void sub_00000001408B5140(Item* pFirst, Item* pLast);   // 0x00000001408B5140\n').items()},al=['p','v'],xdtor='sub_00000001408B5140',params='Item&& t',app='new (%s) Item(static_cast<Item&&>(t));')
R('140535F70','emplace','',AE,Ts={k+d:v for d,ini in (('a',''),('b',' = 0')) for ty in ('int','float') for k0,v in tgrp(SH.replace(' : pObject(nullptr), pCount(nullptr) {}',' : pObject(nullptr), pCount(nullptr) {}'),[('Shared_@','tOwner',0,'c'),('Triple_@','tFrom',0x10,'v'),(ty,'n1C'+ini,0x1C,'v'),(ty,'n20'+ini,0x20,'v')],ctor=True,post='void sub_00000001401B1C30(Item* pFirst, Item* pLast);   // 0x00000001401B1C30\n').items() for k in [k0+ty[0]]},al=['p','v'],xdtor='sub_00000001401B1C30')
SMALL='''struct Few_@
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom;               // 0x10, top bit: the room inside
    void* aRoom[%d];                         // 0x18

    __forceinline Few_@()
    {
%s    }
};
'''
def few(n,cap,o,nm):
    q=['        nCount = 0;\n','        pItems = aRoom;\n','        nRoom = 0x%016X;\n'%(cap|1<<63)]; q=[q,[q[1],q[0],q[2]],[q[1],q[2],q[0]],[q[0],q[2],q[1]]][o]
    return (SMALL%(n,''.join(q))).replace('Few_@',nm)
R('140651040','emplace','',AE+' and gives it back',Ts={'%d%d'%(o,z):(xt(o,'Text_@',0x20,0x1F).replace('    char aText[0x20];','    char aText[0x20];') if z else few(4,0x1F,o,'Text_@'))+few(6,3,o,'Few_@')+IT%'''    Text_@ tText;                           // 0x00
    Few_@ tFew;                             // 0x38
    void* p80 = nullptr;                    // 0x80
    long long n88 = -1;                     // 0x88
    float r90 = 1.0f;                       // 0x90
    float r94 = 1.0f;                       // 0x94
''' for o in (0,1,2,3) for z in (0,1)},al=['p','v'],reloc='sub_0000000140651B60',glob='141A86620')
def lk(off,L='1415DCA10',U='1415DCA18',at=0):
    def f(s,o=None):
        m=re.search(r'\n// (0x\w+)\nvoid (Vector_\w+)::PushBack\((.*?)\)\n',s); V=m[2]; va=V[7:]
        s=s.replace(m[0],'\n__forceinline void %s::PushBack(%s)\n'%(V,m[3])).rstrip().replace('    void PushBack(','    __forceinline void PushBack(')
        s=s.replace('#include <new>\n','#include <new>\nextern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);\nextern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);\n')
        return s+'''
struct Owner_%s
{
%s
    void Add(void* pItem);
};

// %s
void Owner_%s::Add(void* pItem)
{
    AcquireSRWLockExclusive(this);
    Item t;
    t.p00 = pItem;
    tItems.PushBack(t);
    ReleaseSRWLockExclusive(this);
}
'''%(va,('    char a00[0x%X];\n    %s tItems;           // 0x%X\n'%(off,V,off)),m[1],va)
    return f
def lkf(Loff,off,ln):
    def f(s,o=None):
        s=ins(s); i=s.index('// writes through'); va=re.search(r'struct Inserter_(\w+)',s)[1]
        s=s[:i]
        s=s.replace('#include <new>\n','#include <new>\nextern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void* pLock);\nextern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void* pLock);\n',1)
        return s+'''struct Owner_%s
{
    char a00[0x%X];
    Vector_%s tItems;           // 0x%X

    void Add(void* pItem);
};

// 0x0000000%s
void Owner_%s::Add(void* pItem)
{
    AcquireSRWLockExclusive(this);
    tItems.PushBack(pItem);
    ReleaseSRWLockExclusive(this);
}
'''%(va,off,va,off,va,va)
    return f
for v,off in (('140901330',8),('1409010A0',0x820)):
    R(v,'push','','adds a pointer to the list under the lock',Ts={'a':'typedef void* Item;\n'},nm='Entry_'+v,plain=1,copy='*pTo = *p;',app='*(%s) = %s;',al=['p','v'],xf=lkf(0,off,0),one=[0,1,2])
R('1401401B0','push','''struct Item
{
    void* a00[33];                          // 0x00

    Item(const Item& t);   // 0x0000000140096E20
};
void sub_00000001400964F0(Item* pFirst, Item* pLast);   // 0x00000001400964F0
''',PU,xdtor='sub_00000001400964F0',al=['p','v'],one=[1,2],copy='new (pTo) Item(*p);')
R('1404BDF80','push','',PU,Ts={'a':'struct Item\n{\n    void* a00[5];                           // 0x00\n};\n','b':'struct Item\n{\n    float a00[10];                          // 0x00\n};\n'},plain=1,al=['v','p'],copy='new (pTo) Item(*p);')
def msg(vt,mv,fields,o=0,k=0,dt=1):
    ini=['pVtbl(%s)'%vt]+['%s(0)'%n for t,n in fields]
    if k==1: ini=ini[1:]+ini[:1]
    if k==2: ini=ini[1:2]+ini[:1]+ini[2:]
    c='    __forceinline Message_@()%s {}\n'%(' : '+', '.join(ini)) if o==0 else '    __forceinline Message_@()\n    {\n%s    }\n'%''.join('        %s;\n'%re.sub(r'\((.*)\)',r' = \1',x) for x in ini)
    return '''extern const void* const %s[];   // 0x%s
struct Message_@
{
    const void* const* pVtbl;               // 0x00
%s
%s    void %s(Message_@* pOther);   // 0x%s
    __forceinline Message_@(Message_@&& t) : Message_@() { %s(&t); }
%s};
'''%(vt,vt[2:],''.join('    %s %s;\n'%x for x in fields),c,mv,mv[4:],mv,'    __forceinline ~Message_@() { reinterpret_cast<void (*)(Message_@*, unsigned int)>(const_cast<void*>(pVtbl[0]))(this, 0); }\n' if dt else '')
M5=[('void*','p08'),('int','n10'),('int','n14'),('int','n18'),('int','n1C'),('int','n20')]
def one1(s): return s.replace('Message_@','Item')
R('141119BC0','reserve','',RD,Ts={'%d%d'%(o,k):one1(msg('g_00000001417D5408','sub_00000001411D4940',[('void*','p08'),('void*','p10'),('void*','p18'),('void*','p20'),('void*','p28'),('void*','p30'),('void*','p38'),('int','n40'),('int','n44'),('int','n48'),('void*','p50'),('void*','p58')],o,k)) for o in(0,1) for k in(0,1,2)},al=['p','v'])
def takev(pre):  # the same smart pointers, moved by taking each field through a reference; three spellings
    TK='template <class T> __forceinline T Take_@(T& r)\n{\n    T const v = r;\n    r = nullptr;\n    return v;\n}\n'
    r={'':pre}
    a=pre.replace('pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }','pObject(Take_@(t.pObject)), pCount(Take_@(t.pCount)) {}').replace('pObject(t.pObject), pCount(t.pCount) { t.pCount = nullptr; }','pObject(t.pObject), pCount(Take_@(t.pCount)) {}')
    r['x']=TK+a
    SW='template <class T> __forceinline void Swap_@(T& a, T& b)\n{\n    T const v = a;\n    a = b;\n    b = v;\n}\n'
    r['s']=SW+pre.replace('pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }','pObject(nullptr), pCount(nullptr) { Swap_@(pObject, t.pObject); Swap_@(pCount, t.pCount); }').replace('pObject(t.pObject), pCount(t.pCount) { t.pCount = nullptr; }','pObject(t.pObject), pCount(nullptr) { Swap_@(pCount, t.pCount); }')
    return r
WK='''struct Count_@
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
};
extern "C" long _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Weak_@
{
    void* pObject;                          // 0x00
    Count_@* pCount;                        // 0x08

    __forceinline Weak_@(Weak_@&& t) : pObject(t.pObject), pCount(t.pCount) { t.pCount = nullptr; }
    __forceinline ~Weak_@()
    {
        if (pCount && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&pCount->nWeaks), -1) == 1)
            pCount->DeleteThis();
    }
};
struct Four_@
{
    float a[4];
};
'''
R('14057B0B0','reserve','',RD,Ts={k+x:v for x,pre in takev(WK).items() for k,v in tgrp(pre,[('Weak_@','tOwner',0,'c'),('void*','p10',0x10,'v'),('Four_@','t18',0x18,'v'),('int','n28',0x28,'v')]).items()},al=['p','v'],glob='141E169A8')
from trees import ztree,mtree
R('1410F4660','emplace','',AE,Ts={k:one1(v) for k,v in mtree('g_00000001417D2E00','sub_00000001411C5AE0',[('void*','p08',8,'nullptr'),('int','n10',0x10,'0'),('int','n14',0x14,'0'),('int','n18',0x18,'0'),('int','n1C',0x1C,'0'),('int','n20',0x20,'0'),('int','n24',0x24,'0')],maxn=120).items() if not k.endswith('6J') or 1},al=['p','v'])
R('140C6A9B0','reserve','',RD,Ts={n+ty+m[0]:v for ty,lt in(('int',None),('float',None),('int',['n10']),('float',['n10'])) for n0,b in mtree('g_00000001417CBF80','sub_00000001411765B0',[('void*','p08',8,'nullptr'),(ty,'n10',0x10,'0'),('int','n14',0x14,'0'),('int','n18',0x18,'0'),('int','n1C',0x1C,'0'),('int','n20',0x20,'0')],dt=0,maxn=60,late=lt).items() for n in [n0+('L' if lt else '')] for m,v in tgrp(b+nodt(text('String_1407B9370',0x38,0x31,ctor='00000001407B9370')),
 [('Message_@','tMessage',0,'c'),('String_1407B9370','tName',0x28,'c'),('int','n78',0x78,'v'),('bool','b7C',0x7C,'v'),('void*','p80',0x80,'v'),('void*','p88',0x88,'v'),('bool','b90',0x90,'v'),('void*','p98',0x98,'v')],want=['01234567'],post='void sub_0000000140C1A010(Item* pFirst, Item* pLast);   // 0x0000000140C1A010\n').items()},xdtor='sub_0000000140C1A010',align=8,al=['p','v'])
GA2='opens a gap for some elements at a place in the array, growing the storage when it is full'
R('1402EC290','gap','struct Item\n{\n    int n00;                                // 0x00\n};\n',GA2,cntp=1,els='*pTo = *p;',elsw='all',assign='*--pTo = *--pLast;',plain=1,gm=[0],al=['p','v'])
R('1406AE670','push','','appends an element by moving it in; it may be one of the array\'s own',Ts=tgrp('''struct Pool_@
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern Pool_@* g_0000000141A87F18;   // 0x0000000141A87F18
struct Block_@
{
    void* pMemory;                          // 0x00

    __forceinline Block_@(Block_@&& t) : pMemory(t.Release()) {}
    __forceinline void* Release() { void* const p = pMemory; pMemory = nullptr; return p; }
    __forceinline ~Block_@()
    {
        if (pMemory)
            reinterpret_cast<Pool_@*>(&g_0000000141A87F18)->Free(pMemory);
    }
};
''',[('void*','p00',0,'v'),('void*','p08',8,'v'),('Block_@','tBlock',0x10,'c'),('bool','b18',0x18,'v')]),mv=1,al=['v','p'])
SFULL='''struct Count_@
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
};
extern "C" long _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Shared_@
{
    void* pObject;                          // 0x00
    Count_@* pCount;                        // 0x08

    __forceinline Shared_@() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_@(Shared_@&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    __forceinline ~Shared_@()
    {
        if (pCount && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&pCount->nUses), -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&pCount->nWeaks), -1) == 1)
                pCount->DeleteThis();
        }
    }
};
'''
R('140111A40','emplace','',AE,Ts={k+i+x:v for x,pre in takev(SFULL).items() for i in('',' = 0') for k,v in tgrp(pre,[('Shared_@','tOwner',0,'c'),('int','n10'+i,0x10,'v'),('int','n14'+i,0x14,'v')],ctor=True).items()},glob='1419E6620',ret=0,al=['p','v'],nothis=1)
def tcopy(name,size,cap,fn): return text(name,size,cap,fn='0000000000000000').replace('    void sub_0000000000000000(%s* pOther);   // 0x0000000000000000\n'%name,'    void sub_%s(const char* pFrom, unsigned long long nCount);   // 0x%s\n'%(fn,fn)).replace('sub_0000000000000000(&t);','sub_%s(t.pText, t.nLength);'%fn).replace('__forceinline %s(%s&& t)'%(name,name),'__forceinline %s(const %s& t)'%(name,name))
R('141142580','push','',PU,Ts={'a':tcopy('Text_@',16,15,'000000014005CDA0')+IT%'''    void* p00;                              // 0x00
    Text_@ tText;                           // 0x08
'''},copy='new (pTo) Item(*p);',al=['p','v'])
def i138(k):
    A=text('String_000000014005D060',16,15,ctor='000000014005D060'); A=nodt(A)
    P=lambda n,m,post='':'struct %s\n{\n%s};\n'%(n,m)
    p=A+P('Half_@','    int n00;                                // 0x00\n    String_000000014005D060 tText;          // 0x08\n    int n30;                                // 0x30\n    short n34;                              // 0x34\n')
    p2=A+P('Tag_@','    int n00;                                // 0x00\n    short n04;                              // 0x04\n')+P('Half_@','    int n00;                                // 0x00\n    String_000000014005D060 tText;          // 0x08\n    Tag_@ tTag;                             // 0x30\n')
    p3=A+P('Name_@','    int n00;                                // 0x00\n    String_000000014005D060 tText;          // 0x08\n')+P('Tag_@','    int n00;                                // 0x00\n    short n04;                              // 0x04\n')+P('Half_@','    Name_@ tName;                           // 0x00\n    Tag_@ tTag;                             // 0x30\n')
    base={'a':p,'b':p2,'c':p3}[k[0]]
    tail={'1':'    Half_@ tFirst;                          // 0x00\n    Half_@ tSecond;                         // 0x38\n    String_000000014005D060 tText;          // 0x70\n    int n98;                                // 0x98\n',
          '2':'    Half_@ aHalf[2];                        // 0x00\n    String_000000014005D060 tText;          // 0x70\n    int n98;                                // 0x98\n',
          '3':'    Half_@ tFirst;                          // 0x00\n    Rest_@ tRest;                           // 0x38\n',
          '4':'    Half_@ tFirst;                          // 0x00\n    Half_@ tSecond;                         // 0x38\n    Last_@ tLast;                           // 0x70\n'}[k[1]]
    if k[1]=='3': base+=P('Rest_@','    Half_@ tSecond;                         // 0x00\n    String_000000014005D060 tText;          // 0x38\n    int n98;                                // 0x60\n')
    if k[1]=='4': base+=P('Last_@','    String_000000014005D060 tText;          // 0x00\n    int n28;                                // 0x28\n')
    return base+P('Item',tail+'\n    Item(Item&& t) = default;\n')+'Item* sub_0000000141382B90(Item* pTo, const Item* pFrom);   // 0x0000000141382B90\nvoid sub_0000000141382AF0(Item* pFirst, Item* pLast);   // 0x0000000141382AF0\n'
R('141382430','push','',PU,Ts={k:i138(k) for k in ('a1','a2','a3','a4','b1','b2','b3','b4','c1','c2','c3','c4')},xdtor='sub_0000000141382AF0',one=[1,2],app='sub_0000000141382B90(%s, &%s);',al=['p','v'])
R('1407C1970','push','','appends an element by moving it in; it may be one of the array\'s own',Ts={'a':'''extern "C" __declspec(noreturn) void sub_000000014157AA18();   // 0x000000014157AA18
extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)
struct Slot_@
{
    void* pThread;                          // 0x00

    __forceinline Slot_@(Slot_@&& t) : pThread(t.pThread) { t.pThread = nullptr; }
    __forceinline ~Slot_@()
    {
        if (pThread)
            sub_000000014157AA18();
    }
};
struct Gate_@
{
    volatile long long nBusy;               // 0x00

    __forceinline Gate_@() : nBusy(0) {}
    __forceinline ~Gate_@()
    {
        while (nBusy)
            _mm_pause();
    }
};
struct Item
{
    Slot_@ tSlot;                           // 0x00
    Gate_@ tGate;                           // 0x08
    void* p10;                              // 0x10

    __forceinline Item(Item&& t) : tSlot(static_cast<Slot_@&&>(t.tSlot)), p10(nullptr) {}
    __forceinline ~Item() { if (tSlot.pThread) sub_000000014157AA18(); }
};
'''},mv=1,al=['v','p'])
