# sp.py VA template 'regex' [workers] : sparse random search (each choice stays 0 with probability 1-P); prints hits; T seconds, P=0.06; BIG=index:prob list for choices drawn evenly
import sys,os,re,random
va,tp,rx=sys.argv[1:4]; W0=int(sys.argv[4]) if len(sys.argv)>4 else 2
sys.argv=['fv.py',va,tp,'1']
code=open('/home/claude/l15/fv.py').read().split("if os.environ.get('HC')")[0].replace("'/tmp/fv/%X'%va","'/tmp/sp/%X'%va")
code=code.replace("return difflib","global HIT\n    if RX and RX.search(d): HIT.append(k)\n    return difflib")
R=eval("rb'''"+rx+"'''"); RX=re.compile(R,re.S) if rx else None; HIT=[]
exec(code)
P=float(os.environ.get('P','0.06')); rnd=random.Random(time.time()); best=0; n=0; hs=False; cur=[0]*len(alts); Hs=set(); seen=set()
with ThreadPoolExecutor(W0) as ex:
    B0=[(0,)*len(alts)]
    while time.time()-t0<lim and best<0.999999:
        B=B0; B0=[]
        while len(B)<16:
            c=tuple(rnd.randrange(len(a)) if rnd.random()<(P if len(a)>1 else 0) else (cur[i] if hs else 0) for i,a in enumerate(alts)); hs=rnd.random()<.6
            if c not in seen: seen.add(c); B.append(c)
        for r in ex.map(one,B):
            if not r: continue
            n+=1; nz=lambda k:{i:int(x) for i,x in enumerate(k.split('_')) if x!='0'}
            if r[0]>best: best=r[0]; cur=list(map(int,r[1].split('_'))); open('/tmp/spb_%X'%va,'w').write(repr((best,nz(r[1])))); print('%.4f'%best,r[2],nz(r[1]),flush=True); os.system('cp /tmp/sp/%X/v%s.cpp /tmp/sp_%s.cpp'%(int(va if isinstance(va,str) else '%X'%va,16),fnk(r[1]),'%X'%va if not isinstance(va,str) else va))
            if r[1] in HIT and r[1] not in Hs: Hs.add(r[1]); print('HIT %.4f'%r[0],r[2],nz(r[1]),flush=True); os.system('cp /tmp/sp/%X/v%s.cpp /tmp/sphit_%X_%d.cpp'%(va,fnk(r[1]),va,len(Hs)))
        for f in os.listdir(W): os.remove(os.path.join(W,f))
print('done',n,'best %.4f'%best,'hits',len(Hs))
