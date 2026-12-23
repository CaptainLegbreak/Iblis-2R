# sy.py VA SIZE : disassembly with call targets and data resolved to addresses, a declaration from the solved sources for each callee
import sys,struct,capstone,re,subprocess,glob
v=int(sys.argv[1],16); n=int(sys.argv[2]); R='/home/claude/iblis-2r/'
raw=open('/root/image/d2r95032.pe','rb').read()
pe=struct.unpack_from('<I',raw,0x3c)[0]; k=struct.unpack_from('<H',raw,pe+6)[0]; o=pe+24+struct.unpack_from('<H',raw,pe+20)[0]
S=[struct.unpack_from('<IIII',raw,o+40*i+8) for i in range(k)]
def rd(a,n):
    for vs,va,rs,ro in S:
        if va<=a-0x140000000<va+max(vs,rs): return raw[ro+a-0x140000000-va:ro+a-0x140000000-va+n]
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64); c=set(); row=[]
for i in md.disasm(rd(v,n),v):
    t=i.mnemonic+' '+i.op_str
    m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',t)
    if m:
        a=i.address+i.size+int(m[1]+m[2],16); t=t.replace(m[0],'[%X]'%a)
        if i.mnemonic=='lea':
            b=rd(a,40); b=b.split(b'\0')[0] if b else b''
            if len(b)>3 and all(32<=x<127 for x in b): t+=' "%s"'%b.decode()
            else: c.add('%X'%a)
    if i.mnemonic in('call','jmp') and i.op_str.startswith('0x'):
        a=int(i.op_str,16)
        if not v<=a<v+n: c.add('%X'%a); t='%s %X'%(i.mnemonic,a)
    row.append('%x %s'%(i.address-v,re.sub(r'\bptr ','',t)))
for i in range(0,len(row),4): print(' | '.join(row[i:i+4]))
import os
for a in sorted(c):
    p=R+'queue/matched/%s/candidate.cpp'%a; d=''
    if os.path.exists(p):
        s=open(p,errors='replace').read(); m=re.search(r'// 0x0*%s[^\n]*\n(?:\s*//[^\n]*\n)*([^\n{]*)'%a,s); d='def '+(m[1] if m else '?')
    else:
        g=subprocess.run("grep -rhm1 '0x0*%s\\b' %squeue/matched/*/candidate.cpp 2>/dev/null | grep '(' | sort | uniq -c | sort -rn | head -2"%(a,R),shell=True,capture_output=True,text=True).stdout
        d=g.strip()
    print(a,d[:260])
