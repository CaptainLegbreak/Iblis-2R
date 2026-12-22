# nport.py VA TWIN : work/<VA>/n0.cpp = the twin's source with every address moved (by instruction index), own type names
import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import sys,re,os
os.chdir(_R)
import json; from img import dis,q
F={int(f[0],16):f[1] for f in json.load(open('build/functions.json'))['functions']}
import consistency; reg=consistency.registry(); nc=consistency.names_csv()
def est(a):
    k='0x%016X'%a; e=reg['functions'].get(k) or reg['data'].get(k); n=e['name'] if e else nc.get(k,{}).get('name')
    return n
def refs(v):
    o=[]
    for i in dis(v,F[v]):
        m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',i.op_str)
        if m: o.append(i.address+i.size+(1 if m[1]=='+' else -1)*int(m[2],16))
        elif (i.mnemonic=='call' or i.mnemonic[0]=='j') and i.op_str.startswith('0x') and not v<=int(i.op_str,16)<v+F[v]: o.append(int(i.op_str,16))
        else: o.append(None)
    return o
def port(v,t):
    p=next(x for x in('queue/matched/%X/candidate.cpp'%t,'queue/submitted/%X/candidate.cpp'%t) if os.path.exists(x))
    s=open(p,errors='replace').read(); mv={}
    import difflib
    def masked(x): return [i.mnemonic+' '+re.sub(r'0x[0-9a-f]+|\b\d+\b','N',re.sub(r'\[rip [+-] 0x[0-9a-f]+\]','[G]',i.op_str)) for i in dis(x,F[x])]
    ra,rb=refs(t),refs(v)
    for op,i,j,k,l in difflib.SequenceMatcher(None,masked(t),masked(v),autojunk=False).get_opcodes():
        if op=='equal' or j-i==l-k:
            for a,b in zip(ra[i:j],rb[k:l]):
                if a and b and a!=b: mv.setdefault(a,b)
    R=0x7FF76C4C0000-0x140000000
    for a,b in list(mv.items()):          # vtables: move their slots too
        for k in range(16):
            try: x,y=q(a+8*k)-R,q(b+8*k)-R
            except Exception: break
            if not(0x140001000<=x<0x1415dc000 and 0x140001000<=y<0x1415dc000): break
            if x!=y: mv.setdefault(x,y)
    mv[t]=v; ren={}
    for a,b in mv.items():
        m=re.search(r'(?m)^(?!#)[^\n]*?([A-Za-z_][\w:~]*)\s*(?:\[[^\]]*\])?\s*(?:\([^;{]*\)[^;{]*)?;\s*// 0x%016X'%a,s); e=est(b)
        if m and e and m[1].split('::')[-1]!=e.split('::')[-1] and a!=t: ren[m[1].split('::')[-1]]='@@'+e.split('::')[-1]
    for a,b in mv.items(): s=re.sub(r'(?<![0-9A-Fa-f])(0*)%X(?![0-9A-Fa-f])'%a,lambda m:'@'+('%016X'%b if len(m[1])>4 else '%X'%b),s)
    for a,b in ren.items():
        a2=a
        for x,y in mv.items(): a2=re.sub(r'(0*)%X$'%x,lambda m:'@'+('%016X'%y if len(m[1])>4 else '%X'%y),a2)
        s=s.replace(a2,b) if '@' in a2 else re.sub(r'\b%s\b'%re.escape(a2),b,s)
    s=s.replace('@','')
    os.makedirs('work/%X'%v,exist_ok=True); open('work/%X/n0.cpp'%v,'w').write(re.sub(r'^// Ported by tools.*\n','',s)); return s
if __name__=='__main__': port(int(sys.argv[1],16),int(sys.argv[2],16))
