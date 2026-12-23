# rx.py 'python bytes regex' : where in the code, by function, M = recorded
import sys,os,json,re,bisect; sys.path.insert(0,'/home/claude/s'); os.chdir('/home/claude/iblis-2r'); import vt
d=vt.d; f=json.load(open('build/functions.json'))['functions']; a=[int(x[0],16) for x in f]
pat=re.compile(eval("rb'''"+sys.argv[1]+"'''"),re.S); o0=vt.off(0x140001000); tot={}
for m in pat.finditer(d,o0,o0+0x15a0000):
    va=0x140001000+m.start()-o0; i=bisect.bisect_right(a,va)-1; k='%X'%a[i]
    tot.setdefault((k,'M' if os.path.isdir('queue/matched/'+k) else '-',f[i][1],f[i][2]),[]).append(hex(va))
for k,v in tot.items(): print(*k,len(v),*v[:3])
