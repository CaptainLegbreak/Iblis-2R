# recorded home-slot matches: does any instruction of the original touch two home slots at once, or part of a slot that took part?
import sys,json,re; sys.path.insert(0,'/tmp/lay/hs/tools')
from common import *
import homeslot
from capstone import x86
img=Image(settings()['image']); n=0
for v in open('/tmp/hsl.txt').read().split():
    c=img.unwind_chain(int(v,16)-BASE); I=list(homeslot._md().disasm(img.read(c[0][0],c[-1][1]-c[0][0]),0)); d,f=homeslot._depths(I)
    h=json.load(open('/tmp/boardrepo/queue/matched/%s/result.json'%v))['homeslot'][0]; sl={int(x,16) for x in re.findall(r'\+(0x[0-9a-f]+)',h)}; k='local' if 'local(s)' in h else 'save'
    for i,e in zip(I,d):
        for op in i.operands:
            if op.type==x86.X86_OP_MEM and op.mem.base==x86.X86_REG_RSP and op.mem.index==0:
                a=op.mem.disp-e
                if 8<=a<40 and i.id!=x86.X86_INS_LEA:
                    if a//8!=(a+op.size-1)//8: print(v,k,'two slots',i.mnemonic,i.op_str,h[:110]); n+=1
                    elif k=='save' and a%8 and a//8*8 in sl: print(v,k,'part of a slot',i.mnemonic,i.op_str,h[:110]); n+=1
print('found',n)
