# varfile: where the sums read the capacity word x where the xor reads it
import re,sys
va=sys.argv[1]; s=open(f'work/{va}/candidate.cpp').read()
P='t.' if re.search(r't\.nCapacity (?:\+|/|>>)',s) else ''
C=P+'nCapacity'; self_='&t' if P else 'this'
m=re.search(r'\n( +)(?:const )?unsigned long long nNew = [^\n]*\n(?: +if \(nNew < nWanted\)\n +nNew = nWanted;\n)? +(?:t\.)?nCapacity = nNew;\n',s); old=m[0]; ind=m[1]
U='unsigned long long '; u=U.strip()
W='''struct RoomWord { unsigned long long nCapacity : 63; unsigned long long bNotOwned : 1; };
struct Words3 { unsigned long long a, b, c; };
static __forceinline unsigned long long Same(unsigned long long n) { return n; }
static __forceinline unsigned long long SameRef(const unsigned long long& n) { return n; }
'''
g='#include <new>\n' if '#include <new>\n' in s else s[:s.index('\n')+1]
hd=(g,g+W)
WW=f'reinterpret_cast<{u}*>({self_})[2]'
M='0x7FFFFFFFFFFFFFFF'; H='0x8000000000000000'
def src(k,n):
    return {'P':([],WW),
    'L':([f'const {U}{n} = {WW};'],n),
    'V':([f'{U}{n} = {WW};'],n),
    'S':([f'const Words3 {n} = *reinterpret_cast<const Words3*>({self_});'],n+'.c'),
    'R':([f'const {U}& {n} = {WW};'],n),
    'Q':([f'const {U}{n}v = {WW};',f'const {U}* const {n} = &{n}v;'],'*'+n),
    'F':([f'const {U}{n} = Same({WW});'],n),
    'G':([f'const {U}{n} = SameRef({WW});'],n),
    'B':([f'const RoomWord {n} = reinterpret_cast<const RoomWord*>({self_})[2];'],f'({n}.nCapacity | (static_cast<{u}>({n}.bNotOwned) << 63))')}[k]
def L(*l): return '\n'+''.join(ind+x+'\n' for x in l)
V={}
for a in 'PLVSQF':
  for b in 'PLVSQF':
    pa,wa=src(a,'nA'); pb,wb=src(b,'nB')
    x=f'({wa} & {M})'
    for f,g2 in {'m':[f'{U}nNew = {x} + {x} / 2;','if (nNew < nWanted)','    nNew = nWanted;'],'s':[f'const {U}nNew = {x} + ({x} + {x} / 2 >= nWanted ? {x} / 2 : nWanted - {x});']}.items():
      if f=='m' or b in 'PLS':
        V[a+b+f]=[hd,(old,L(*pa,*g2,*pb,f'{WW} = {wb} ^ (({wb} ^ nNew) & {M});'))]
