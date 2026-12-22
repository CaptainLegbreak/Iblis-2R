# imgdiff.py VA1 VA2 : aligned diff of two image functions
import sys,json,re,struct,difflib,capstone
j=json.load(open(__import__('os').path.expanduser('~/.iblis-2r.json'))); d=open(j['image'],'rb').read()
F={x[0][-9:].upper():x[1] for x in json.load(open('build/functions.json'))['functions']}
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64)
pe=struct.unpack_from('<I',d,0x3c)[0]; ns=struct.unpack_from('<H',d,pe+6)[0]; op=struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,pe+24+op+40*k+8) for k in range(ns)]
def dis(v):
    va=int(v,16); r=va-0x140000000; n=F[v.upper().zfill(9)]
    for vs,vad,rs,rp in S:
        if vad<=r<vad+vs: b=d[rp+r-vad:rp+r-vad+n]
    out=[]
    for i in md.disasm(b,va):
        s=i.mnemonic+' '+i.op_str
        k=re.sub(r'\[rip [+-] (?:0x)?[0-9a-f]+\]','[G]',s)
        if (i.mnemonic[0]=='j') : k=i.mnemonic
        m=re.search(r'\[rip ([+-]) (0x[0-9a-f]+)\]',s)
        if m: s+=' ;%X'%(i.address+i.size+int(m[1]+m[2],16))
        out.append((i.address-va,s,k))
    return out
if len(sys.argv)==2:
    for a,s,k in dis(sys.argv[1]): print('%4x %s'%(a,s))
else:
    A,B=dis(sys.argv[1]),dis(sys.argv[2]); sm=difflib.SequenceMatcher(None,[x[2] for x in A],[x[2] for x in B],autojunk=False); print('ratio %.4f'%sm.ratio())
    for t,a,b,c,e in sm.get_opcodes():
        if t=='equal': continue
        print('--')
        for k in range(max(b-a,e-c)): print(' * %-60s | %s'%('%x %s'%A[a+k][:2] if a+k<b else '','%x %s'%B[c+k][:2] if c+k<e else ''))
