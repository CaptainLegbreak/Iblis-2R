# dd.py VA [obj] [ctx] : diff of our target function against the image, instruction by instruction (names dropped)
import where
import signal; signal.signal(signal.SIGPIPE,signal.SIG_DFL)
import sys,re,struct,difflib,json,os
from common import *
import capstone, idx
va=int(sys.argv[1],16); o=sys.argv[2] if len(sys.argv)>2 and sys.argv[2]!='-' else where.REPO+'/work/%X/candidate.obj'%va
ctx=int(sys.argv[3]) if len(sys.argv)>3 else 1
obj=Obj(o)
src=o[:-4]+'.cpp'; defs,refs=markers(src)
name=[k for k,v in defs.items() if v==va][0]
f=[s for s in obj.symbols.values() if s['type']==0x20 and s['sec']>0 and (undecorate_base(s['name'])==name or undecorate_base(s['name']).split('::')[-1]==name.split('::')[-1])]
f=f[0]; sec=obj.sections[f['sec']-1]
rel={r[0]:undecorate_base(obj.symbols[r[1]]['name']) for r in sec['relocs']}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
def norm(i,start,end,r=None):
    s=i.op_str
    if (i.mnemonic[0]=='j' or i.mnemonic=='call') and s.startswith('0x'): s='T' if i.mnemonic!='call' else 'F'
    s=re.sub(r'\[rip [+-] 0x[0-9a-f]+\]|\[rip\]','[G]',s)
    return (i.mnemonic+' '+s.replace('qword ptr ','q').replace('dword ptr ','d').replace('byte ptr ','b').replace('xmmword ptr ','x')).strip()
end=len(sec['data'])
ours=[];oa=[]
for i in md.disasm(sec['data'][f['value']:end],0):
    ours.append(norm(i,0,end)); oa.append(i.address)
n=functions()[va_key(va)]['size']; orig=[];ra=[]
for i in md.disasm(idx.rd(va,n),va): orig.append(norm(i,va,va+n)); ra.append(i.address-va)
sm=difflib.SequenceMatcher(None,ours,orig,autojunk=False)
print('ours %d ins %d B, image %d ins %d B, ratio %.3f'%(len(ours),end-f['value'],len(orig),n,sm.ratio()))
for g in sm.get_grouped_opcodes(ctx):
    print('@@ ours +%x image +%x'%(oa[min(g[0][1],len(oa)-1)],ra[min(g[0][3],len(ra)-1)]))
    for tag,a,b,c,d in g:
        if tag=='equal':
            for k in range(a,b): print('   '+ours[k])
        else:
            for k in range(a,b): print(' - '+ours[k])
            for k in range(c,d): print(' + '+orig[k])
