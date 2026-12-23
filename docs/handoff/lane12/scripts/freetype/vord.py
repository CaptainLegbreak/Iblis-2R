# vord.py VA FILE N : order of the helper bodies and prototypes
import sys,re,random; sys.path.insert(0,'/root')
from bt import *
va,p=sys.argv[1:3]; s=open(p).read(); V=[]
parts=re.split(r'(?m)^(?=static (?:__forceinline|__declspec))',s); head=parts[0]; k=re.search(r'(?m)^(//[^\n]*\n)*\w[^\n;]*sub_0000000%s\([^;]*?\)\n\{'%va,parts[-1]).start(); main=parts[-1][k:]; parts[-1]=parts[-1][:k]; H=parts[1:]
pro='\n'.join(re.match(r'[^{]*?\)(?=\s*\{)',h).group(0)+';' for h in H)+'\n\n'
def put(t,k):
    q='/root/x/ft/probe/vr_%s_%s.cpp'%(va,k); open(q,'w').write(t); V.append(q)
put(head+pro+main+'\n'+'\n'.join(H),'after'); put(head+pro+'\n'.join(H[::-1])+main,'rev')
hp=head.split('\n'); i0=min(i for i,l in enumerate(hp) if re.search(r'\);\s+// 0x',l)); P=[l for l in hp[i0:] if re.search(r'\);\s+// 0x',l)]; h0='\n'.join(hp[:i0]); rest='\n'.join(l for l in hp[i0:] if l not in P)
put(h0+'\n'.join(P[::-1])+'\n'+rest+''.join(H)+main,'prev')
for n in range(int(sys.argv[3])):
    random.seed(n); q=P[:]; random.shuffle(q); g=H[:]; random.shuffle(g); put(h0+'\n'.join(q)+'\n'+rest+pro+''.join(g)+main,'r%d'%n)
R=compile_units(V)
print('; '.join('%s %s'%(q.split('_')[-1][:-4],score(R[q],va,lambda n:'sub_0000000%s@'%va in n) if R[q] else 'ERR') for q in V))
