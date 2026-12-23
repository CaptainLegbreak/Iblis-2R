import sys; sys.argv=['x']; sys.path[:0]=[__import__('os').path.abspath(__file__).rsplit('/contrib/',1)[0]+'/contrib/classreg/lib/rgx','/tmp']
from full3 import *
from ext2 import rg3
def slots(t):
    a='    Slot();   // 0x00000001407E3970\n'
    if a not in t: return
    ts=re.search(r'struct Traits80\n\{.*?\n\};\n',t,re.S).group(0) if 'struct Traits80\n' in t else None
    fixes={'':lambda x:x,'S78':lambda x:x.replace(ts,ts.replace('void* p78; ','Slot t78; ').replace(', p78(0)','')) if ts else x}
    for n,b in {'ext':a,'inl':'    Slot() : nValue(0) {}\n','force':'    __forceinline Slot() : nValue(0) {}\n','noinl':'    // 0x00000001407E3970\n    __declspec(noinline) Slot() : nValue(0) {}\n','body':'    Slot() { nValue = 0; }\n','nob':'    __declspec(noinline) Slot() { nValue = 0; }\n'}.items():
        for fn,f in fixes.items():
            yield n+fn,f(t.replace(a,b))
if __name__=='__main__':
  for V,g in ((0x140F77E50,'fu'),(0x140F9DAF0,'fu'),(0x140FBBD50,'candidate'),(0x1407E8C50,'fu'),(0x140F78250,'fu')):
    t=open('work/%X/%s.cpp'%(V,g)).read(); L=list(slots(t))
    print('%X orig '%V,rg3(mass.orig(V)))
    O=mass.orig(V)
    for n,u in L:
        try: c=mass.code(V,[u])[0]; print('   %-10s'%n,mass.diff(O,c),rg3(c))
        except SystemExit as e: print(n,str(e)[-200:])
