import sys; sys.argv=['x']; sys.path[:0]=[__import__('os').path.dirname(__import__('os').path.abspath(__file__))]
from full3 import *
from regs import seq
import os
def rg3(c):
    a=[x for x in c if re.match(r'mov r\w+, rax$',x)][0]; o=[x for x in c if re.match(r'mov r\w+, rcx$',x)][0]
    return a[4:7]+' '+o[4:7]+' | '+seq(c)
ST=[]
def ext(t,k):
    x=''.join('    pClass->%s = %s%d;\n'%(['p20','n1C','p28','p30','p38','n10','nSize','szCategory'][i],['(void*)','','(void*)','(void*)','(void*)','','','(char*)'][i],i+5) for i in range(k))
    return re.sub(r'\n    (pClass|tClass\.v)->Finish\(',lambda m:'\n'+x.replace('pClass',m.group(1))+m.group(0)[1:],t)
F={0x140F006F0:'candidate',0x140EEDBF0:'candidate',0x140EEB3F0:'candidate',0x140F10690:'candidate',0x140F0D150:'candidate',0x140F07570:'candidate',0x140EF3B20:'fu',0x140F37A80:'fu',0x140EF3F20:'fu',0x140777B30:'fu',0x140FC40F0:'fu',0x140F304B0:'fu'}
if __name__=='__main__':
    for V,f in F.items():
        p='work/%X/%s.cpp'%(V,f)
        if not os.path.exists(p): print('no',p); continue
        t=open(p).read(); print('%X orig '%V,rg3(mass.orig(V)))
        for k in range(0,4):
            try: print('   ',k,rg3(mass.code(V,[ext(t,k)])[0]))
            except SystemExit as e: print(str(e)[-200:])
