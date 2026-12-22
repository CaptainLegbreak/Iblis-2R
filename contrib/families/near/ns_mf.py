# ns_mf.py VA... : MergeFrom with a repeated message field (optional) and one arena string, unknown fields as a string at +8
import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import json,re,sys,os
0
from img import rd as R0,dis
S={int(f[0],16):f[1] for f in json.load(open('build/functions.json'))['functions']}
cstr=lambda a:R0(a,400).split(b'\0')[0].decode()
for v in sys.argv[1:]:
    a=int(v,16); path=[]; line=None; T=[]
    for i in dis(a,S[a]):
        T.append(i.mnemonic+' '+i.op_str)
        m=re.search(r'rip ([+-]) 0x(\w+)',i.op_str)
        if i.mnemonic=='lea' and m:
            t=i.address+i.size+int(m[2],16)*(1 if m[1]=='+' else -1)
            if R0(t,2)==b'D:': path.append(cstr(t))
        m=re.match(r'dword ptr \[rsp \+ 0x40\], 0x(\w+)$',i.op_str)
        if m and i.mnemonic=='mov': line=int(m[1],16)
    s=open(f'work/{v}/n0.cpp').read(); p=path[0].replace('\\','\\\\')
    N=f'Message_{a:016X}'; rep='lea rdx, [rsi + 0x40]' in T
    s=s[:s.find('struct Message_00000001')]
    s=re.sub(r'// Written by contrib.*\n','',s)
    s=re.sub(r'void sub_0000000140746EE0\(void\* pTo.*\n(// iblis.*\n)?','',s); s=re.sub(r'void sub_0000000140C2B580.*\n(// iblis.*\n)?','',s)
    s=re.sub(r'void sub_000000014005F130\(void\* pTo, const void\* pFrom\);.*\n','',s); s=s.replace('struct sub_0000000140746EE0','struct LogFinisher_ProtoMerge').replace('(void)0 : sub_0000000140746EE0()','(void)0 : LogFinisher_ProtoMerge()')
    if rep: s+='void sub_0000000140746EE0(void* pTo, const void* pFrom);   // 0x0000000140746EE0\n// iblis: differs repeated field merge keeps a void* physical view of the field object\n'
    s+='void sub_0000000140C2B580(void* pThis, const void* pValue);   // 0x0000000140C2B580\n// iblis: differs keeps a void* view of the string/field merge helper argument\n\n'
    L=['// The unknown fields, kept as a string with a 16-byte inline buffer.',f'struct UnknownFields_{v}','{','    char* pData;                            // 0x00','    unsigned long long nSize;               // 0x08','    unsigned long long nCapacity;           // 0x10','    char aBuffer[0x10];                     // 0x18','};','',f'struct {N}','{','    const void* pVtbl;                      // 0x00',f'    UnknownFields_{v} unknown_fields;'.ljust(44)+'// 0x08','    unsigned int has_bits;                  // 0x30','    int nCachedSize;                        // 0x34','    const void* f_38;                       // 0x38']
    if rep: L+=['    unsigned char f_40[0x20];               // 0x40']
    L+=['','    bool has_38() const { return (has_bits & 1u) != 0; }',f'    void MergeFrom(const {N}& from);','};','',f'// 0x{a:016X}',f'void {N}::MergeFrom(const {N}& from)','{',f'#line {line} "{p}"','    GOOGLE_CHECK_NE(&from, this);']
    if rep: L+=['    sub_0000000140746EE0(&this->f_40, &from.f_40);']
    L+=['    if (from.has_bits & 0xffu)','    {','        if (from.has_38())','            sub_0000000140C2B580(this, from.f_38);','    }','    sub_000000014005F130(&this->unknown_fields, from.unknown_fields.pData, (__int64)from.unknown_fields.nSize);','}','']
    open(f'work/{v}/e1.cpp','w').write(s+'\n'.join(L)); print(v,line,p[-50:])
