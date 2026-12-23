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
F={0x140F84A20:'candidate',0x140F71F20:'candidate',0x140F6F720:'candidate',0x140F949C0:'candidate',0x140F91480:'candidate',0x140F8B8A0:'candidate',0x140F77E50:'fu',0x140FBBD50:'fu',0x140F78250:'fu',0x1407E8C50:'fu',0x1410483C0:'fu',0x140FB47E0:'fu'}
if __name__=='__main__':
    for V,f in F.items():
        p='work/%X/%s.cpp'%(V,f)
        if not os.path.exists(p): print('no',p); continue
        t=open(p).read(); print('%X orig '%V,rg3(mass.orig(V)))
        for k in range(0,4):
            try: print('   ',k,rg3(mass.code(V,[ext(t,k)])[0]))
            except SystemExit as e: print(str(e)[-200:])
