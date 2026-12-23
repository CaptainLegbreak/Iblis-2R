# patsearch.py REGEX(bytes, python escapes) [TEXT] : verified functions whose image bytes hold the pattern (and whose source holds TEXT)
import glob,re,sys,json,struct
img=open('/home/claude/image/d2r95032.pe','rb').read()
pe=struct.unpack_from('<I',img,0x3c)[0]; n=struct.unpack_from('<H',img,pe+6)[0]; o=pe+24+struct.unpack_from('<H',img,pe+20)[0]
secs=[struct.unpack_from('<IIII',img,o+40*i+8) for i in range(n)]
def off(va):
    r=va-0x140000000
    for vs,v,rs,p in secs:
        if v<=r<v+max(vs,rs): return r-v+p
d=json.load(open('/home/claude/iblis-2r/build/functions.json')); fs=d['functions'] if isinstance(d,dict) else d
F={}
for f in fs:
    if isinstance(f,dict): F[int(str(f['va']),16)]=f['size']
    else: F[int(f[0],16) if isinstance(f[0],str) else f[0]]=f[1]
P=re.compile(sys.argv[1].encode().decode('unicode_escape').encode('latin1'),re.S); TX=sys.argv[2] if len(sys.argv)>2 else ''
if __name__=='__main__':
    for g in glob.glob('/home/claude/iblis-2r/queue/matched/*/*.cpp'):
        v=g.split('/')[-2]
        try:a=int(v,16)
        except: continue
        if a not in F: continue
        t=open(g,errors='replace').read()
        if TX and TX not in t: continue
        if P.search(img[off(a):off(a)+F[a]]): print(v,F[a])
