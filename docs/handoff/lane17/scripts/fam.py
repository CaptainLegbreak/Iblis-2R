"""fam.py GROUP... : members of a look-alike group (lane14/clusters.txt), queue state, and how each differs from the first (addresses masked)."""
import re,sys,os,struct,capstone,difflib
d=open('/root/image-filled/d2r95032.pe','rb').read(); md=capstone.Cs(3,8)
pe=struct.unpack_from('<I',d,0x3c)[0]; o=struct.unpack_from('<H',d,pe+20)[0]
vs,va0,rs,ro=struct.unpack_from('<IIII',d,pe+24+o+8)
def dis(va,n): b=va-0x140000000-va0+ro; return [i.mnemonic+' '+i.op_str for i in md.disasm(d[b:b+n],va)]
Q='/home/claude/iblis-2r/queue/'
if __name__=='__main__':
    for l in open('/mnt/project-files/d2r/lane14/clusters.txt'):
        p=l.split()
        if p[0] not in sys.argv[1:]: continue
        ref=None; print('#### group',*p[:3])
        for x in p[4:]:
            v,n=x.split('/'); L=dis(int(v,16),int(n)); key=[re.sub(r'0x14[0-9a-f]{7}|rip \+ 0x[0-9a-f]+','@',q) for q in L]
            st=[q for q in('matched','submitted','claimed','attempted','untried') if os.path.exists(Q+q+'/'+v) or os.path.exists(Q+q+'/'+v+'.json')]
            print(v,n,st,[q[5:] for q in L if q.startswith('call 0x')])
            if ref is None: ref=key; continue
            for t,a,b,c,e in difflib.SequenceMatcher(None,ref,key,autojunk=False).get_opcodes():
                if t!='equal': print('     ',(' ; '.join(ref[a:b])+'  =>  '+' ; '.join(key[c:e]))[:260])
