# ad.py VA: compact annotated disassembly for AI functions (P[n] = wAiParam[n][difficulty], calls named)
import sys,re; sys.path.insert(0,'/home/claude/s')
from q import D,off
import capstone,json
F={int(a,16):n for a,n,*_ in json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']}
N={0x14038CB80:'InitMode',0x14038C4A0:'SetMode',0x1403D47E0:'Idle',0x1403D4A30:'WalkTo',0x1403D4660:'UseSkill',0x1403D48B0:'IdleC680',0x1403D4950:'IdleC720',0x14074FF70:'RetAddr',0x14074FB60:'Halt',0x1414E7F88:'exit',0x14032D070:'Refresh',0x1403F5EB0:'SetAiState',0x14034E540:'Kill',0x1402EF0E0:'CmdGet',0x1402EEF70:'CmdSet'}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
va=int(sys.argv[1],16); n=F[va]
I=list(md.disasm(D[off(va):off(va)+n],va)); T={int(i.op_str,16) for i in I if i.mnemonic[0]=='j' and i.op_str.startswith('0x')}
line=''
def fl():
    global line
    if line: print(line); line=''
SK=len(sys.argv)>2 and sys.argv[-1]=='s'
STOP=0
for i in I:
    if i.address in T: fl(); print('%X:'%(i.address&0xfffff),end=' ')
    s=i.op_str
    m=re.search(r'\[(\w+) \+ (\w+)\*2 \+ (0x[0-9a-f]+)\]',s)
    if m and 0x90<=int(m[3],16)<0xC0 and (int(m[3],16)-0x90)%6==0: s=s.replace('word ptr '+m[0],'P[%d]{%s,%s}'%((int(m[3],16)-0x90)//6,m[1],m[2]))
    m=re.search(r'rip ([+-]) 0x([0-9a-f]+)',s)
    if m: s=re.sub(r'\[rip[^\]]*\]','[%X]'%(i.address+i.size+(1 if m[1]=='+' else -1)*int(m[2],16)),s)
    s=s.replace('dword ptr ','d').replace('qword ptr ','q').replace('byte ptr ','b').replace('word ptr ','w').replace('xmm','x')
    if i.mnemonic in('call','jmp') and s.startswith('0x'):
        a=int(s,16); s=N.get(a,'%X'%a if not va<=a<va+n else '>%X'%(a&0xfffff))
    elif i.mnemonic[0]=='j' and s.startswith('0x'): s='>%X'%(int(s,16)&0xfffff)
    if SK:
        if i.mnemonic=='imul' and '0x6ac690c5' in s: s='ROLL '+s.split(',')[0]
        elif i.mnemonic in('mul','pop','push') or re.match(r'(eax, 0x51eb851f|edx, 5$|eax, edx, 0x64|r\w+, 0x20$|\w+, \[rsp|\w+, \w\[\w+ \+ 0x2[8c]\]$|d\[\w+ \+ 0x2[8c]\], \w+$)',s) and i.mnemonic in('mul','pop','push','mov','shr','imul','lea'): continue
        elif i.mnemonic=='sub' and s.endswith(', eax'): continue
        if s=='RetAddr': fl(); print('ASSERT'); break
    t='%s %s'%(i.mnemonic,s)
    line+=(' | ' if line else '')+t
    if i.mnemonic[0]=='j' or i.mnemonic in('call','ret') or len(line)>170: fl()
fl()
