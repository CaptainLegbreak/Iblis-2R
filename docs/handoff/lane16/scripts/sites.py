import sys, struct
sys.path.insert(0,'/home/claude/iblis-2r/tools')
import ltcg
target=int(sys.argv[1],16)
d=open('/root/img-filled/d2r95032.pe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]
nsec=struct.unpack_from('<H',d,pe+6)[0]; opt=struct.unpack_from('<H',d,pe+20)[0]
base=struct.unpack_from('<Q',d,pe+24+24)[0]
sh=pe+24+opt
sites=[]
for i in range(nsec):
    o=sh+40*i; name=d[o:o+8].rstrip(b'\0'); vs,va,rs,ro=struct.unpack_from('<IIII',d,o+8)
    ch=struct.unpack_from('<I',d,o+36)[0]
    if not ch&0x20000000: continue
    sec=d[ro:ro+rs]
    p=sec.find(b'\xe8')
    while p!=-1:
        if p+5<=len(sec):
            rel=struct.unpack_from('<i',sec,p+1)[0]
            src=base+va+p
            if src+5+rel==target: sites.append(src)
        p=sec.find(b'\xe8',p+1)
print(len(sites),[hex(s) for s in sites])
