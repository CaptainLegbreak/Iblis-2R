# vtb.py ADDR...: number of slots of the vtable at ADDR (up to the next address the code refers to, or a non-code word)
import sys,struct,re,os; sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','tools'))
from common import *
img=Image(settings()['image'])
tx=[x for x in img.secs if x[0]=='.text'][0]; code=img.read(tx[1],tx[2]); b=BASE+tx[1]; R=set()
for m in re.finditer(rb'[\x48\x4c]\x8d[\x05\x0d\x15\x1d\x25\x2d\x35\x3d]',code):
    i=m.start()
    if i+7<=len(code): R.add(b+i+7+struct.unpack('<i',code[i+3:i+7])[0])
for a in sys.argv[1:]:
    t=int(a,16); print('==',a)
    for i in range(80):
        x=struct.unpack('<Q',img.read(t-BASE+8*i,8))[0]
        if not (0x140001000<=x<0x14154e000) or (i and t+8*i in R): break
        print(i,'%X'%x)
