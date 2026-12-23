import where
import ast,sys,os,re,multiprocessing as mp,shutil,collections
from common import *
import capstone, idx, ltcg, pgo
from capstone import x86
import match
INV={'je':'jne','jl':'jge','jg':'jle','jb':'jae','ja':'jbe','js':'jns','jo':'jno','jp':'jnp'}; INV.update({v:k for k,v in list(INV.items())})
md=capstone.Cs(3,8)
def norm(i):
    s=re.sub(r'\[rip(?: [+-] \w+)?\]','[G]',i.op_str)
    return i.mnemonic+' '+s
def graph(code,base,reloc):
    """addr->(text,succ) ; reloc(off,size)->bool"""
    ins=list(md.disasm(code,base)); g={}; end=base+len(code)
    nxt={}
    for k,i in enumerate(ins): nxt[i.address]=ins[k+1].address if k+1<len(ins) else None
    for i in ins:
        m=i.mnemonic; imm=i.op_str.startswith('0x')
        t=int(i.op_str,16) if imm and (m[0]=='j' or m=='call') else None
        if t is not None and (reloc(i.address,i.size) or not base<=t<end): t='X'
        if m=='jmp':
            if t is None: g[i.address]=('jmp '+re.sub(r'\[rip.*','[G]',i.op_str),[])
            elif t=='X': g[i.address]=('jmp F',[])
            else: g[i.address]=(None,[t])
        elif m[0]=='j': g[i.address]=(m,[t,nxt[i.address]])
        elif m=='ret': g[i.address]=('ret',[])
        elif m=='nop': g[i.address]=(None,[nxt[i.address]])
        elif m=='int3': g[i.address]=('int3',[])
        elif m=='call' and t is not None: g[i.address]=('call F',[nxt[i.address]])
        else: g[i.address]=(norm(i) if not reloc(i.address,i.size) or '[rip' in i.op_str else norm(i)+' @R',[nxt[i.address]])
    return g
def res(g,a):
    n=0
    while a in g and g[a][0] is None and n<50: a=g[a][1][0]; n+=1
    return a
def iso(g,a0,h,b0,noret=()):
    m={}; inv={}; st=[(a0,b0)]; bad=[]; dup=0; n=0
    while st:
        a,b=st.pop(); a=res(g,a); b=res(h,b)
        if a not in g or b not in h:
            if (a in g)!=(b in h): bad.append((a,b,'end'))
            continue
        if (a,b) in m: continue
        m[(a,b)]=1; n+=1
        if n>20000: break
        x,s=g[a]; y,t=h[b]
        if inv.setdefault(b,a)!=a: dup+=1
        if x==y or (x.endswith('@R') and x.split(' ')[0]==y.split(' ')[0]):
            st+=list(zip(s,t))
        elif len(s)==2 and len(t)==2 and INV.get(x)==y:
            st+=[(s[0],t[1]),(s[1],t[0])]
        else:
            bad.append((a,b,x,y))
            if len(bad)>12: break
            if len(s)==1 and len(t)==1: st.append((s[0],t[0]))
    A=[a for a,b in m]; B=[b for a,b in m]
    return bad,len(A)-len(set(A)),len(B)-len(set(B)),n
def our(src,va,w):
    ok,out=compile_unit(src,w)
    if not ok: return None
    obj=Obj(w); defs,refs=markers(src)
    name=[k for k,v in defs.items() if va_key(v)==va_key(va)]
    if not name: return None
    name=name[0]
    f=[s for s in obj.functions() if undecorate_base(s['name'])==name] or [s for s in obj.functions() if undecorate_base(s['name']).split('::')[-1]==name.split('::')[-1]]
    if not f: return None
    c=match.Comparer(img,obj,defs,refs); f=f[0]; notes=[]
    try:
        o2,r=ltcg.strip(obj,f,c.marker_for,ltcg.table(False))
        if o2: obj=o2; f=obj.symbols[f['idx']]; notes.append('strip%d'%len(r))
    except Exception as e: pass
    try:
        if pgo.interesting(obj,f):
            o2,r=pgo.normalise(obj,f)
            if o2: obj=o2; f=obj.symbols[f['idx']]; notes.append('pgo')
    except Exception as e: pass
    sec=obj.sections[f['sec']-1]
    later=[s['value'] for s in obj.symbols.values() if s['sec']==f['sec'] and s['type']==0x20 and s['value']>f['value']]
    end=min(later) if later else len(sec['data'])
    rel={r[0] for r in sec['relocs']}
    return graph(bytes(sec['data'][f['value']:end]),f['value'],lambda a,n:any(o in rel for o in range(a,a+n))),f['value'],notes,end-f['value']
img=None
def one(d,src=None):
    global img
    if img is None: img=Image(settings()['image'])
    va=int(d,16); src=src or where.REPO+'/queue/attempted/%s/best.cpp'%d
    if not os.path.exists(src): return d,None
    w='/tmp/iso/%s'%d; os.makedirs(w,exist_ok=True); s=w+'/c.cpp'; shutil.copy(src,s)
    try:
        r=our(s,'0x'+d,w+'/c.obj')
        if not r: return d,None
        g,a0,notes,sz=r
        n=functions()[va_key(va)]['size']
        h=graph(idx.rd(va,n),va,lambda a,k:False)
        bad,d1,d2,cnt=iso(g,a0,h,va)
        return d,len(bad),d1,d2,cnt,notes,n,sz,[tuple(hex(q) if isinstance(q,int) else q for q in x) for x in bad[:3]]
    except Exception as e: return d,'ERR '+repr(e)[:100]
    finally: shutil.rmtree(w,ignore_errors=True)
if __name__=='__main__':
    if len(sys.argv)>2 and sys.argv[1]=='-f': print(one(sys.argv[2],sys.argv[3])); sys.exit()
    ds=sorted(os.listdir(where.REPO+'/queue/attempted')); done={ast.literal_eval(l)[0] for l in open('/tmp/iso.txt')}; ds=[d for d in ds if d not in done and os.path.exists(where.REPO+'/queue/attempted/%s/best.cpp'%d)]
    if len(sys.argv)>1: ds=ds[::int(sys.argv[1])]
    with mp.Pool(4) as p, open('/tmp/iso.txt','a') as f:
        for r in p.imap_unordered(one,ds): f.write(repr(r)+'\n'); f.flush()
