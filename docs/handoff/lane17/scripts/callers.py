"""callers.py VA [max]: open functions that call VA, smallest first, with size and best attempt score"""
import sys,os;sys.path[:0]=['/home/user/s','/home/claude/iblis-2r/tools'];os.chdir('/home/claude/iblis-2r')
from common import *
im=Image(settings()['image']); T=int(sys.argv[1],16); out=[]
for k,f in functions().items():
    va=int(k,16); n='%X'%va
    if f['size']<20 or any(os.path.isdir('queue/%s/%s'%(q,n)) for q in('matched','submitted')): continue
    d=im.read(va-BASE,f['size']); i=d.find(b'\xe8'); c=0
    while i>=0 and i+5<=len(d):
        if va+i+5+int.from_bytes(d[i+1:i+5],'little',signed=True)==T: c+=1
        i=d.find(b'\xe8',i+1)
    if c: out.append((f['size'],n,c,'attempted' if os.path.isdir('queue/attempted/'+n) else ''))
for x in sorted(out)[:int(sys.argv[2]) if len(sys.argv)>2 else 40]: print(*x)
print(len(out))
