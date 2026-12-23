"""sites.py VA [n]: every call/jmp site of VA with the n instructions before it, plus address-taken counts. For dropped-args checks."""
import struct,bisect,sys,re,capstone
d=open('/root/image-filled/d2r95032.pe','rb').read(); B=0x140000000
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=struct.unpack_from('<H',d,pe+20)[0]
S=[(d[pe+24+o+40*i:pe+32+o+40*i],)+struct.unpack_from('<IIII',d,pe+24+o+40*i+8) for i in range(n)]
def off(v):
    for _,vs,va,rs,ro in S:
        if va<=v-B<va+rs: return ro+v-B-va
ex,exs=struct.unpack_from('<II',d,pe+24+112+24); e=off(B+ex)
F=sorted((B+a,B+b) for a,b,_ in struct.iter_unpack('<III',d[e:e+exs//12*12])); st=[f[0] for f in F]; md=capstone.Cs(3,8)
t=int(sys.argv[1],16); N=int(sys.argv[2]) if len(sys.argv)>2 else 14; c=j=lea=0
for nm,vs,va,rs,ro in S:
    if not nm.startswith(b'.text'): continue
    x=d[ro:ro+rs]
    for m in re.finditer(b'[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]',x):
        p=m.start()
        if p+7<=rs and B+va+p+7+struct.unpack_from('<i',x,p+3)[0]==t: lea+=1
    for m in re.finditer(b'[\xe8\xe9]',x):
        p=m.start()
        if p+5>rs or B+va+p+5+struct.unpack_from('<i',x,p+1)[0]!=t: continue
        a=B+va+p; f=F[bisect.bisect_right(st,a)-1]; k='call' if x[p]==0xe8 else 'jmp'; c+=k=='call'; j+=k=='jmp'
        L=[i for i in md.disasm(d[off(f[0]):off(f[0])+max(f[1],a+5)-f[0]],f[0]) if i.address<=a]
        print('==',k,hex(a),'in',hex(f[0]),'' if a<f[1] else '(outside unwind range)')
        for i in L[-N:]: print('  ',hex(i.address)[-6:],i.mnemonic,i.op_str)
print('calls',c,'jumps',j,'lea refs',lea,'pointer refs',d.count(struct.pack('<Q',t)))
