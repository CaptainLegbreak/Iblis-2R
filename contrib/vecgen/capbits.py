# varfile: keep the sums, write the new capacity word by hand from a local copy of the old one
import re,sys
va=sys.argv[1]; s=open(f'work/{va}/candidate.cpp').read()
P='t.' if re.search(r't\.nCapacity (?:\+|/|>>)',s) else ''
C=P+'nCapacity'; self_='&t' if P else 'this'
m=re.search(r'\n( +)(?:t\.)?nCapacity = nNew;\n',s); old=m[0]; ind=m[1]
k=re.search(r'\n +(?:const )?unsigned long long n(?:New|More|Half|Step) = [^\n]*',s)[0]
U='unsigned long long '; u=U.strip()
WW=f'reinterpret_cast<{u}*>({self_})[2]'; M='0x7FFFFFFFFFFFFFFF'; H='0x8000000000000000'
S={'y':f'((nWord ^ nNew) & {M}) ^ nWord','z':f'nWord ^ ((nNew ^ nWord) & {M})','w':f'(nWord & {H}) | (nNew & {M})','v':f'(nNew & {M}) | (nWord & {H})','q':f'((nNew ^ nWord) & {M}) ^ nWord','h':f'nNew ^ ((nNew ^ nWord) & {H})'}
V={'base':[]}
D={'L':f'const {U}nWord = {WW};','R':f'{U}& nWord = {WW};','S':f'struct {{ {U}v; }} tW = {{ {WW} }}; {U}& nWord = tW.v;','B':None}
for a,e in S.items():
    for d,t in D.items():
        if d=='B': continue
        V[a+d+'0']=[(k,'\n'+ind+t+k),(old,f'\n{ind}{WW} = {e};\n')]
        V[a+d+'1']=[(old,f'\n{ind}{t}\n{ind}{WW} = {e};\n')]
b='RoomBits'
g='#include <new>\n' if '#include <new>\n' in s else s[:s.index('\n')+1]
W=(g,g+'struct RoomBits { unsigned long long nCapacity : 63; unsigned long long bNotOwned : 1; };\n')
RW=f'reinterpret_cast<RoomBits*>({self_})[2]'
V['bA']=[W,(old,f'\n{ind}RoomBits tNew;\n{ind}tNew.nCapacity = nNew;\n{ind}tNew.bNotOwned = {P}bNotOwned;\n{ind}{RW} = tNew;\n')]
V['bB']=[W,(old,f'\n{ind}RoomBits tNew = {RW};\n{ind}tNew.nCapacity = nNew;\n{ind}{RW} = tNew;\n')]
V['bC']=[W,(old,f'\n{ind}{RW}.nCapacity = nNew;\n')]
