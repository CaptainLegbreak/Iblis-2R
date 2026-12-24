"""Functions that link one built-in script function. python3 bind.py VA... -> /root/s/eq/b_VA.cpp"""
import sys,re
S=open('/root/s/eq/binding_ok.cpp').read()
UN={'140845720':('struct sub_0000000140845720_Object;\nvoid sub_0000000140845720(sub_0000000140845720_Object* pObject, void* pUnused, void (*pfnCallback)(void*, void*));'),
'140845730':('struct Obj140845730;\nvoid sub_0000000140845730(Obj140845730* pThis, void* p2, void (*pfnCallback)(void* p1, void* p2, void* p3));'),
'140845780':('void sub_0000000140845780(void** ppValue, void* pUnused, void (*pfnCallback)(void*));'),
'1405ADFD0':('struct D2Args1405ADFD0Strc;\nvoid sub_00000001405ADFD0(D2Args1405ADFD0Strc* pArguments, void* pUnused, void (*pFunction)(void*, void*, void*, void*));')}
# va: (name, flags, kind, n10, [given (name,type)], [taken], unpack, function)
D={
'1407E6C60':('vvAllocateLight_SI',0x20,8,None,[],[('UIDHandle',6)],'140845720','1409112E0'),
'1407E6860':('vvHasTeleported_SI',0x20,None,None,[],[('HasTeleported',1)],'140845780','14092DA30'),
'1407E9760':('vvCreateAnimatedModelInstance_SI',0xA0,2,None,[],[('AnimatedModelInstanceIds',8)],'140845720','140926C30'),
'1407E8650':('vvAllocateDecal_SI',0x20,8,None,[('IsInfinite',1)],[('UIDHandle',6)],'140845730','1409117E0'),
'1407E9240':('vvKillDecalImmediate_SI',0x20,8,None,[('UIDHandle',6)],[('KillImmediate',5)],'140845730','140911A50'),
'1407E6340':('vvWindDirection_SI',0x20,None,None,[('WorldPosition',0xB)],[('WindDirection',0xB)],'140845720','140928670'),
'1407E8B70':('vvUpdateDecal_SI',0xA0,8,None,[('UIDHandle',6),('IsDead',1)],[('Output',9)],'1405ADFD0','140911910'),
'1407E9B60':('vvDestroyAnimatedModelInstance_SI',0xA0,2,None,[('AnimatedModelInstanceIds',8),('IsDead',1)],[('Success',1)],'1405ADFD0','140926EF0'),
'1407E7060':('vvUpdateLight_SI',0xA0,8,None,[('UIDHandle',6),('IsDead',1)],[('Output',9)],'1405ADFD0','1409113F0'),
'1407E7730':('vvUpdateTeleportLight_SI',0xA0,8,None,[('UIDHandle',6),('IsDead',1),('HasOverlay',1),('TeleportPosition',0xB)],[('FinalPosition',0xB)],'140845750','140911530'),
'1405A5110':('vvLinearWorldPhysicsExplosion_SI',0xA0,None,1,[('WorldPosition',0xB),('Forward',0xB),('Radius',9),('Magnitude',9)],[('WorldPosition',0xB)],'1405ADFF0','1405D8900'),
'1405A5B20':('vvRadialWorldPhysicsExplosion_SI',0xA0,None,1,[('WorldPosition',0xB),('Radius',9),('Magnitude',9)],[('WorldPosition',0xB)],'1405ADFD0','1405D97E0'),
'1407E8130':('vvKillLightImmediate_SI',0x20,8,None,[('UIDHandle',6)],[('KillImmediate',5)],'140845730','140911700'),
'1407EA230':('vvGetVfxAttenuation_SI',0xA0,0,1,[('WorldPosition',0xB)],[('VfxAttenuation',9)],'140845720','1407DB300'),
}
SFX='140FFEEA0'
import os
FIX={'140F84810':'void sub_0000000140F84810(void*, void*, unsigned int);   // 0x0000000140F84810','140F93760':'void sub_0000000140F93760(void*, void*, void*, void*, void*, void*);   // 0x0000000140F93760'}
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
    i=s.index('void sub_0000000140845720();'); j=s.index('__forceinline bool Link(')
    s=s[:i]+proto(u)+'\n'+proto(fn)+'\n\n'+s[j:]
    i=s.index('// Declares the function "vv')
    h=lambda x:hex(x).upper().replace('X','x') if x>9 else str(x)
    b='// Declares the function "%s" of the visual effects\' scripts and gives their compiler its code.\n// 0x0000000%s\nvoid sub_0000000%s()\n{\n    Declaration_1407E6C60 tDeclaration;\n    tDeclaration.tName = Make("%s");\n'%(n,va,va,n)
    b+='    tDeclaration.nFlags = %s;\n'%h(f)
    if k is not None: b+='    tDeclaration.nKind = %s;\n'%h(k)
    if n10 is not None: b+='    tDeclaration.n10 = %d;\n'%n10
    IX='*(const Index_1407E6C60*)&g_0000000141C48F60'
    for w,ty in g: b+='    tDeclaration.tGiven.Add(Given_1407E6C60(Make("%s"), %d));\n'%(w,ty)
    for w,ty in t: b+='    tDeclaration.tTaken.Add(Value_1407E6C60(Make("%s"), %d, %s));\n'%(w,ty,IX)
    b+='    HeldText_1407E6C60 tSignature(tDeclaration);\n    Link(TextView_1407E6C60(g_0000000141568C30, 0), TextView_1407E6C60(tSignature.tText), Binding_1407E6C60{ (void*)&sub_0000000%s, (void*)&sub_0000000%s, g_0000000141C48F60 });\n}\n'%(u,fn)
    H='''// The signature of a declared function: its name, and the types it takes and gives.
union HeldText_1407E6C60
{
    Text_1407E6C60 tText;
    long long nAddress;

    __forceinline HeldText_1407E6C60(const Declaration_1407E6C60& tDeclaration) : tText(tDeclaration.GetSignature()) {}
    __forceinline ~HeldText_1407E6C60() { tText.~Text_1407E6C60(); }
};

'''
    s=s[:i]+b
    s=s.replace('struct SharedPtr_1407E6C60\n',H+'struct SharedPtr_1407E6C60\n',1)
    s=s.replace('ToText()), n10(0), n14(0) {}','ToText()), nKind(0), n10(0), n14(0) {}')
    G='''// A value that a function is given.
struct Given_1407E6C60
{
    Name_1407E6C60 tName;                   // 0x00
    int nType;                              // 0x08
    int nMode;                              // 0x0C
    int n10;                                // 0x10

    __forceinline Given_1407E6C60(const Text_1407E6C60& t, int nNewType) : tName(t), nType(nNewType), nMode(4), n10(0) {}
    __forceinline Given_1407E6C60(Given_1407E6C60&& t) : tName(static_cast<Name_1407E6C60&&>(t.tName)), nType(t.nType), nMode(t.nMode), n10(t.n10) {}
};

'''
    s=s.replace('// A value that a function takes or gives.\n',G+'// A value that a function gives back, with its index.\n')
    s=s.replace('    __forceinline Value_1407E6C60(const Text_1407E6C60& t, int nNewType) : tName(t), nType(nNewType), nMode(4), n10(0) {}\n','')
    i=s.index('struct Values_1407E6C60\n'); j=s.index('// What a function of the scripts is called')
    q=s[i:j].replace('struct Values_1407E6C60\n','template<class Item> struct Values_1407E6C60\n').replace('Value_1407E6C60','Item')
    s=s[:i]+q+s[j:]
    s=s.replace('Values_1407E6C60 tGiven;    ','Values_1407E6C60<Given_1407E6C60> tGiven;').replace('Values_1407E6C60 tTaken;    ','Values_1407E6C60<Value_1407E6C60> tTaken;')
    if len(g)>1:
        i=s.index('    __forceinline bool SetCapacity('); j=s.index('// What a function of the scripts is called')
        s=s[:i]+open('/root/s/eq/add_ok.txt').read()+s[j:]
    # drop what isn't used
    s=re.sub(r'__forceinline Index_1407E6C60 Invalid\(\).*\n','',s)
    for q in ('TextView','Mangled','Symbol','Binding','SharedPtr'): s=s.replace(q+'_1407E6C60',q+'_'+SFX)
    if va!='1407E6C60': s=s.replace('_1407E6C60','_'+va)
    return s
if __name__=='__main__':
    for va in sys.argv[1:]: open('/root/s/eq/b_%s.cpp'%va,'w').write(make(va))
_proto0=proto
def proto(a):
    import re
    return re.sub(r',\n\s+',', ',_proto0(a))
