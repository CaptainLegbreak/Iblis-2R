# varfile: read the capacity word through a local (or volatile/union) copy when growing
import re,sys
va=sys.argv[1]; s=open(f'work/{va}/candidate.cpp').read()
P='t.' if re.search(r't\.nCapacity (?:\+|/|>>)',s) else ''
C=P+'nCapacity'; self_='&t' if P else 'this'
m=re.search(r'\n( +)(?:const )?unsigned long long nNew = [^\n]*\n(?: +if \(nNew < nWanted\)\n +nNew = nWanted;\n)?',s); old=m[0]; ind=m[1]
new=old
U='unsigned long long '
W='struct RoomWord { unsigned long long nCapacity : 63; unsigned long long bNotOwned : 1; };\n'
g='#include <new>\n' if '#include <new>\n' in s else s[:s.index('\n')+1]
hd=(g,g+W)
sub=lambda x:old.replace(C,x)
V={'base':[]}
R='reinterpret_cast<const RoomWord*>(%s)[2]'%self_
def L(*l): return '\n'+''.join(ind+x+'\n' for x in l)
def fms(x):
    return {'t':L(f'const {U}nNew = {x} + {x} / 2 < nWanted ? nWanted : {x} + {x} / 2;'),
    'm':L(f'{U}nNew = {x} + {x} / 2;','if (nNew < nWanted)','    nNew = nWanted;'),
    's':L(f'const {U}nNew = {x} + ({x} + {x} / 2 >= nWanted ? {x} / 2 : nWanted - {x});')}
x='tRoom.nCapacity'
EX={'s2':L(f'const {U}nNew = {C} + ({x} + {x} / 2 >= nWanted ? {x} / 2 : nWanted - {x});'),
's3':L(f'const {U}nNew = {C} + ({x} + {x} / 2 >= nWanted ? {x} / 2 : nWanted - {C});'),
's4':L(f'const {U}nMore = {x} + {x} / 2 >= nWanted ? {x} / 2 : nWanted - {x};',f'const {U}nNew = {C} + nMore;'),
's5':L(f'const {U}nMore = {C} + {x} / 2 >= nWanted ? {x} / 2 : nWanted - {x};',f'const {U}nNew = {x} + nMore;'),
's6':L(f'const {U}nMore = {x} + {C} / 2 >= nWanted ? {C} / 2 : nWanted - {x};',f'const {U}nNew = {C} + nMore;')}
F0=fms(x); F0.update(EX)
for k,f in F0.items():
    V['cp'+k]=[hd,(old,L(f'const RoomWord tRoom = {R};')+f[1:])]
    V['cq'+k]=[hd,(old,L(f'RoomWord tRoom;',f'tRoom = {R};')+f[1:])]
    V['cr'+k]=[hd,(old,L(f'RoomWord tRoom;',f'reinterpret_cast<{U.strip()}&>(tRoom) = reinterpret_cast<const {U.strip()}*>({self_})[2];')+f[1:])]
for k,f in fms('(nWord & 0x7FFFFFFFFFFFFFFF)').items():
    V['wd'+k]=[(old,L(f'const {U}nWord = reinterpret_cast<const {U.strip()}*>({self_})[2];')+f[1:])]
for k,f in fms('tSelf.nCapacity').items():
    ty=re.search(r'struct ((?:Vector|Array|Table|List)\w*)',s)[1]
    V['vc'+k]=[(old,L(f'const {ty} tSelf = {"t" if P else "*this"};')+f[1:])]
