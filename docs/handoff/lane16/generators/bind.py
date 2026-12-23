"""Functions that link one built-in script function. python3 bind.py VA... -> /root/s/eq/b_VA.cpp"""
import sys,re
S=open('/root/s/eq/binding_ok.cpp').read()
UN={'1408B6BA0':('struct sub_00000001408B6BA0_Object;\nvoid sub_00000001408B6BA0(sub_00000001408B6BA0_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));'),
'1408B6BB0':('struct Obj1408B6BB0;\nvoid sub_00000001408B6BB0(Obj1408B6BB0* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));'),
'1408B6C00':('void sub_00000001408B6C00(void** ppValue, void* pUnused, void (*pfnCallback)(void*));'),
'14061D930':('struct D2Args14061D930Strc;\nvoid sub_000000014061D930(D2Args14061D930Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));')}
# va: (name, flags, kind, n10, [given (name,type)], [taken], unpack, function)
D={
'140857E10':('vvAllocateLight_SI',0x20,8,None,[],[('UIDHandle',6)],'1408B6BA0','140983E80'),
'140857A10':('vvHasTeleported_SI',0x20,None,None,[],[('HasTeleported',1)],'1408B6C00','1409A0670'),
'14085A910':('vvCreateAnimatedModelInstance_SI',0xA0,2,None,[],[('AnimatedModelInstanceIds',8)],'1408B6BA0','140999870'),
'140859800':('vvAllocateDecal_SI',0x20,8,None,[('IsInfinite',1)],[('UIDHandle',6)],'1408B6BB0','140984380'),
'14085A3F0':('vvKillDecalImmediate_SI',0x20,8,None,[('UIDHandle',6)],[('KillImmediate',5)],'1408B6BB0','1409845F0'),
'1408574F0':('vvWindDirection_SI',0x20,None,None,[('WorldPosition',0xB)],[('WindDirection',0xB)],'1408B6BA0','14099B2B0'),
'140859D20':('vvUpdateDecal_SI',0xA0,8,None,[('UIDHandle',6),('IsDead',1)],[('Output',9)],'14061D930','1409844B0'),
'14085AD10':('vvDestroyAnimatedModelInstance_SI',0xA0,2,None,[('AnimatedModelInstanceIds',8),('IsDead',1)],[('Success',1)],'14061D930','140999B30'),
'140858210':('vvUpdateLight_SI',0xA0,8,None,[('UIDHandle',6),('IsDead',1)],[('Output',9)],'14061D930','140983F90'),
'1408588E0':('vvUpdateTeleportLight_SI',0xA0,8,None,[('UIDHandle',6),('IsDead',1),('HasOverlay',1),('TeleportPosition',0xB)],[('FinalPosition',0xB)],'1408B6BD0','1409840D0'),
'140614100':('vvLinearWorldPhysicsExplosion_SI',0xA0,None,1,[('WorldPosition',0xB),('Forward',0xB),('Radius',9),('Magnitude',9)],[('WorldPosition',0xB)],'14061D950','1406482B0'),
'140614B10':('vvRadialWorldPhysicsExplosion_SI',0xA0,None,1,[('WorldPosition',0xB),('Radius',9),('Magnitude',9)],[('WorldPosition',0xB)],'14061D930','140649190'),
'1408592E0':('vvKillLightImmediate_SI',0x20,8,None,[('UIDHandle',6)],[('KillImmediate',5)],'1408B6BB0','1409842A0'),
'14085B3E0':('vvGetVfxAttenuation_SI',0xA0,0,1,[('WorldPosition',0xB)],[('VfxAttenuation',9)],'1408B6BA0','14084C440'),
}
SFX='141083170'
import os
FIX={'141008AE0':'void sub_0000000141008AE0(void*, void*, unsigned int);   // 0x0000000141008AE0','141017A30':'void sub_0000000141017A30(void*, void*, void*, void*, void*, void*);   // 0x0000000141017A30'}
def proto(fn):
    x=proto0(fn)
    if re.search(r'\(\*Fn\)',x): x=re.sub(r'\bFn\b','Fn_'+fn,x)
    return x
def proto0(fn):
    if fn in FIX: return FIX[fn]
    p='/home/claude/iblis-2r/queue/matched/%s/candidate.cpp'%fn
    if fn in UN: return UN[fn]+'   // 0x0000000'+fn
    if os.path.exists(p):
        m=re.search(r'(?m)^// 0x0*%s\n(?://.*\n)*([^\n{;]*\bsub_0*%s\([^{;]*?\))\s*\n?\{'%(fn,fn),open(p).read())
        if m:
            pr=m[1].strip(); out=''
            for ty in dict.fromkeys(re.findall(r'\b(\w+_\w*[0-9A-F]{6,}\w*)(?=\s*(?:const)?\s*[*&])',pr)): out+='struct %s;\n'%ty
            F0=open(p).read(); W=set(re.findall(r'\w+',pr))
            for ty in list(W):
                q=re.search(r'(?m)^typedef [^;]*\b%s\b[^;]*;'%ty,F0)
                if q: W|=set(re.findall(r'\w+',q[0]))
            for ty in sorted(W):
                if re.search(r'(?m)^(struct|class) %s\b'%ty,F0) and 'struct %s;'%ty not in out: out='struct %s;\n'%ty+out
            for ty in dict.fromkeys(re.findall(r'\b\w+\b',pr)):
                q=re.search(r'(?m)^typedef [^;]*\b%s\b[^;]*;'%ty,open(p).read())
                if q and q[0] not in out: out+=q[0]+'\n'
            return out+pr+';   // 0x0000000'+fn
    return 'void sub_0000000%s();   // 0x0000000%s'%(fn,fn)
def make(va,fl=None):
    n,f,k,n10,g,t,u,fn=D[va]
    s=S
    i=s.index('void sub_00000001408B6BA0();'); j=s.index('__forceinline bool Link(')
    s=s[:i]+proto(u)+'\n'+proto(fn)+'\n\n'+s[j:]
    i=s.index('// Declares the function "vv')
    h=lambda x:hex(x).upper().replace('X','x') if x>9 else str(x)
    b='// Declares the function "%s" of the visual effects\' scripts and gives their compiler its code.\n// 0x0000000%s\nvoid sub_0000000%s()\n{\n    Declaration_140857E10 tDeclaration;\n    tDeclaration.tName = Make("%s");\n'%(n,va,va,n)
    b+='    tDeclaration.nFlags = %s;\n'%h(f)
    if k is not None: b+='    tDeclaration.nKind = %s;\n'%h(k)
    if n10 is not None: b+='    tDeclaration.n10 = %d;\n'%n10
    IX='*(const Index_140857E10*)&g_0000000141D38140'
    for w,ty in g: b+='    tDeclaration.tGiven.Add(Given_140857E10(Make("%s"), %d));\n'%(w,ty)
    for w,ty in t: b+='    tDeclaration.tTaken.Add(Value_140857E10(Make("%s"), %d, %s));\n'%(w,ty,IX)
    b+='    HeldText_140857E10 tSignature(tDeclaration);\n    Link(TextView_140857E10(g_00000001415F6C40, 0), TextView_140857E10(tSignature.tText), Binding_140857E10{ (void*)&sub_0000000%s, (void*)&sub_0000000%s, g_0000000141D38140 });\n}\n'%(u,fn)
    H='''// The signature of a declared function: its name, and the types it takes and gives.
union HeldText_140857E10
{
    Text_140857E10 tText;
    long long nAddress;

    __forceinline HeldText_140857E10(const Declaration_140857E10& tDeclaration) : tText(tDeclaration.GetSignature()) {}
    __forceinline ~HeldText_140857E10() { tText.~Text_140857E10(); }
};

'''
    s=s[:i]+b
    s=s.replace('struct SharedPtr_140857E10\n',H+'struct SharedPtr_140857E10\n',1)
    s=s.replace('ToText()), n10(0), n14(0) {}','ToText()), nKind(0), n10(0), n14(0) {}')
    G='''// A value that a function is given.
struct Given_140857E10
{
    Name_140857E10 tName;                   // 0x00
    int nType;                              // 0x08
    int nMode;                              // 0x0C
    int n10;                                // 0x10

    __forceinline Given_140857E10(const Text_140857E10& t, int nNewType) : tName(t), nType(nNewType), nMode(4), n10(0) {}
    __forceinline Given_140857E10(Given_140857E10&& t) : tName(static_cast<Name_140857E10&&>(t.tName)), nType(t.nType), nMode(t.nMode), n10(t.n10) {}
};

'''
    s=s.replace('// A value that a function takes or gives.\n',G+'// A value that a function gives back, with its index.\n')
    s=s.replace('    __forceinline Value_140857E10(const Text_140857E10& t, int nNewType) : tName(t), nType(nNewType), nMode(4), n10(0) {}\n','')
    i=s.index('struct Values_140857E10\n'); j=s.index('// What a function of the scripts is called')
    q=s[i:j].replace('struct Values_140857E10\n','template<class Item> struct Values_140857E10\n').replace('Value_140857E10','Item')
    s=s[:i]+q+s[j:]
    s=s.replace('Values_140857E10 tGiven;    ','Values_140857E10<Given_140857E10> tGiven;').replace('Values_140857E10 tTaken;    ','Values_140857E10<Value_140857E10> tTaken;')
    if len(g)>1:
        i=s.index('    __forceinline bool SetCapacity('); j=s.index('// What a function of the scripts is called')
        s=s[:i]+open('/root/s/eq/add_ok.txt').read()+s[j:]
    # drop what isn't used
    s=re.sub(r'__forceinline Index_140857E10 Invalid\(\).*\n','',s)
    for q in ('TextView','Mangled','Symbol','Binding','SharedPtr'): s=s.replace(q+'_140857E10',q+'_'+SFX)
    if va!='140857E10': s=s.replace('_140857E10','_'+va)
    return s
if __name__=='__main__':
    for va in sys.argv[1:]: open('/root/s/eq/b_%s.cpp'%va,'w').write(make(va))
_proto0=proto
def proto(a):
    import re
    return re.sub(r',\n\s+',', ',_proto0(a))
