# hd.py VA n: first n instructions of our build of new/VA.cpp
import sys; sys.path.insert(0,'/home/claude/iblis-2r/tools'); import common,struct,capstone,shutil
va,n=sys.argv[1],int(sys.argv[2]); s='/tmp/hd_%s.cpp'%va; shutil.copy('/home/claude/new/%s.cpp'%va,s); ok,o=common.compile_unit(s,s[:-4]+'.obj'); b=open(s[:-4]+'.obj','rb').read()
nsec,_,sp,ns=struct.unpack_from('<HIII',b,2); strt=sp+18*ns; i=0
while i<ns:
    r=b[sp+18*i:sp+18*i+18]; v,sec,ty,cl,na=struct.unpack_from('<IhHBB',r,8)
    if ty==0x20 and sec>0 and r[:4]==b'\0\0\0\0':
        k=strt+struct.unpack('<I',r[4:8])[0]; nm=b[k:b.index(b'\0',k)].decode()
        if va in nm:
            h=20+40*(sec-1); sz,ro=struct.unpack_from('<II',b,h+16); c=b[ro:ro+sz]
            L=[x.mnemonic+' '+x.op_str.replace('dword ptr ','d').replace('qword ptr ','q').replace('byte ptr ','b') for x in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_64).disasm(c,0)][:n]; print(' | '.join(L)); break
    i+=1+na
