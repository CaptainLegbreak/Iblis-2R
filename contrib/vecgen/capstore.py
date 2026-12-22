# varfile: the local copy of the capacity word (max forms) x ways to store the new capacity
import re,sys
va=sys.argv[1]; s=open(f'work/{va}/candidate.cpp').read()
P='t.' if re.search(r't\.nCapacity (?:\+|/|>>)',s) else ''
C=P+'nCapacity'; self_='&t' if P else 'this'
m=re.search(r'\n( +)(?:const )?unsigned long long nNew = [^\n]*\n(?: +if \(nNew < nWanted\)\n +nNew = nWanted;\n)? +(?:t\.)?nCapacity = nNew;\n',s); old=m[0]; ind=m[1]
U='unsigned long long '; u=U.strip()
W='struct RoomWord { unsigned long long nCapacity : 63; unsigned long long bNotOwned : 1; };\n'
g='#include <new>\n' if '#include <new>\n' in s else s[:s.index('\n')+1]
if '#include' not in g and not g.startswith('//'): g=re.search(r'\nstruct ',s)[0]
hd=(g,g+W)
RW=f'reinterpret_cast<RoomWord*>({self_})[2]'; WW=f'reinterpret_cast<{u}*>({self_})[2]'
def L(*l): return '\n'+''.join(ind+x+'\n' for x in l)
G={}
for n,(pre,x) in {'cp':([f'const RoomWord tRoom = {RW};'],'tRoom.nCapacity'),'cv':([f'RoomWord tRoom = {RW};'],'tRoom.nCapacity'),
  'wd':([f'const {U}nWord = {WW};'],'(nWord & 0x7FFFFFFFFFFFFFFF)'),'wv':([f'{U}nWord = {WW};'],'(nWord & 0x7FFFFFFFFFFFFFFF)'),
  'p':([],C)}.items():
    G[n+'m']=(pre+[f'{U}nNew = {x} + {x} / 2;','if (nNew < nWanted)','    nNew = nWanted;'],n)
    G[n+'t']=(pre+[f'const {U}nNew = {x} + {x} / 2 < nWanted ? nWanted : {x} + {x} / 2;'],n)
    G[n+'s']=(pre+[f'const {U}nNew = {x} + ({x} + {x} / 2 >= nWanted ? {x} / 2 : nWanted - {x});'],n)
M='0x7FFFFFFFFFFFFFFF'; H='0x8000000000000000'
S={'a':[f'{C} = nNew;'],
'b':[f'const {U}nSet = nNew;',f'{C} = nSet;'],
'c':[f'{WW} = (({WW} ^ nNew) & {M}) ^ {WW};'],
'd':[f'{WW} = {WW} ^ ((nNew ^ {WW}) & {M});'],
'e':[f'{RW}.nCapacity = nNew;'],
'f':[f'{U}& nSlot = {WW};',f'nSlot = (nSlot & {H}) | (nNew & {M});'],
'g':[f'{U}& nSlot = {WW};',f'nSlot = (nNew & {M}) | (nSlot & {H});'],
}
Sc={'x':[f'tRoom.nCapacity = nNew;',f'{RW} = tRoom;']}
Sw={'y':[f'{WW} = ((nWord ^ nNew) & {M}) ^ nWord;'],'z':[f'{WW} = nWord ^ ((nNew ^ nWord) & {M});'],'w':[f'{WW} = (nWord & {H}) | (nNew & {M});'],'v':[f'{WW} = (nNew & {M}) | (nWord & {H});']}
V={'base':[]}
for k,(pre,n) in G.items():
    T=dict(S)
    if n=='cv': T=Sc
    if n=='wv': continue
    if n=='wd': T.update(Sw)
    for q,l in T.items(): V[k+q]=[hd,(old,L(*pre,*l))]
