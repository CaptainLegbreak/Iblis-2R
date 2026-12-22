# varfile: dead loops that vanish, at every statement position of the inline code and the target
import re,sys,os
va=sys.argv[1]; s=open(f'work/{va}/candidate.cpp').read()
g='#include <new>\n' if '#include <new>\n' in s else None
DEC='''static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
'''
if not g:
    m=re.search(r'\n(?=struct |namespace|class |typedef |extern )',s); g=s[:m.end()]
C={'a':'VanishingLoop(1);','b':'for (int nNone = 0; nNone < 0; ++nNone) {}','c':'for (int nTwice = 0; nTwice < 2; ++nTwice) {}','d':'for (int nOnce = 1; nOnce; --nOnce) {}'}   # nothing volatile: the verifier refuses hand-written volatile accesses, dead ones included (2026-12-22)
if os.environ.get('KINDS'): C={k:v for k,v in C.items() if k in os.environ['KINDS']}
L=s.split('\n'); V={'base':[]}
depth=0; infn=False; pos=[]
# a line is inside a function body when it ends in ';' or '{' and its enclosing brace was opened after a ')' line
st=[]
for i,l in enumerate(L):
    t=l.split('//')[0].rstrip(); t2=t.strip()
    if t2.endswith('{') and t2!='{': st.append(')' in t2 and not t2.startswith(('struct','class','namespace')))
    elif t2=='{':
        p=next((x.split('//')[0].strip() for x in reversed(L[:i]) if x.strip()),'')
        st.append(bool(re.search(r'\)( const)?( noexcept)?$|^else$|^do$|\)$|: .*\)$|\{\}$|\}$',p)) and not p.startswith(('struct','class','union','enum')))
    elif t2.startswith('}'):
        if st: st.pop()
        if st and any(st) and t2=='}': pos.append(i)
        continue
    elif st and st[-1] and t2.endswith(';') and not t2.startswith(('return','break','continue')):
        prev=next((x.split('//')[0].strip() for x in reversed(L[:i]) if x.strip()),'')
        if re.match(r'(if|for|while|else)\b',prev) and not prev.endswith('{'): continue
        nxt=next((x.strip() for x in L[i+1:] if x.strip()),'')
        if nxt.startswith('else'): continue
        pos.append(i); continue
    else: continue
    if t2.endswith('{') and st[-1]: pos.append(i)
pos=[i for i in pos if not any(x.strip().startswith('else') for x in L[i+1:i+2])]
if os.environ.get('POS'):
    a,b=map(int,os.environ['POS'].split(':')); pos=pos[a:b]
class Rep(tuple): pass
for i in pos:
    for k,c in C.items():
        n='\n'.join(L[:i+1]+['            '+c]+L[i+1:])
        n=n.replace(g,g+DEC,1) if g in n else n
        V[f'{k}{i}']=[(s,n)]
if __name__=='__main__' and len(sys.argv)>2: print(len(pos),[L[i].strip()[:60] for i in pos])
