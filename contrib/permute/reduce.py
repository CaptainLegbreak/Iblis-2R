# takes out the steps of a hit that aren't needed: reduce.py VA BASE HIT OUT. Puts back runs of changed tokens for as long as the score stays 0.
import sys,os,re,difflib
sys.path[:0]=[os.path.dirname(os.path.abspath(__file__))]
import steps,automut
def tok(s): return re.findall(r'//[^\n]*|\w+|[ \t]+|\n|.',s)
def ops(a,b): return difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes()
def reduce(va,base,hit,ev=steps.ev,log=None):
    A=tok(base); cur=hit; pre={}
    while True:
        B=tok(cur); O=ops(A,B); C=[i for i,o in enumerate(O) if o[0]!='equal']
        if not C: return cur
        V=[]
        for w in (len(C),64,32,16,12,8,6,5,4,3,2,1):
            if w>len(C): continue
            for q in range(0,len(C)-w+1,max(1,w//4)):
                S=set(C[q:q+w]); t=''.join(''.join(A[i:j] if (n in S or o=='equal') else B[k:l]) for n,(o,i,j,k,l) in enumerate(O))
                V.append((w,t))
        bl=set(base.split('\n')); L=cur.split('\n')
        V+=[(1,'\n'.join(L[:i]+L[i+1:])) for i,x in enumerate(L) if x.strip() and x not in bl]
        ok=False
        V=[(w,t) for w,t in V if t not in pre]
        for i in range(0,len(V),24):
            c=V[i:i+24]; r=ev(va,c)
            for w,t in c: pre[t]=1
            g=[x for x in r if x[0]==0]
            if g:
                g.sort(key=lambda x:-x[1]); cur=g[0][2]; ok=True
                if log: log(len(C),'took back',g[0][1])
                break
        if not ok: return cur
if __name__=='__main__':
    os.makedirs(automut.TMP,exist_ok=True); v,b,h,o=sys.argv[1:5]
    open(o,'w').write(reduce(automut.va_key('0x'+v),open(b,errors='replace').read(),open(h).read(),log=lambda *x:print(*x,flush=True)))
