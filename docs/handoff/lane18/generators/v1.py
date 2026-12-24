from atom import w,W
s=open('/home/claude/iblis-2r/queue/matched/14084E050/candidate.cpp').read()
a=s.index("struct IAllocator_415AEB00\n"); b=s.index("// The standard allocator with")
F={'1408531A0':(0x148,'140846080','140854250','140533370'),'140852DD0':(None,'140845C60','140854430','140845CF0'),'14068EDA0':(None,'140172870','14068CC20','140172910')}
import subprocess,re
for v,(n,mv,cp,dt) in F.items():
    k=subprocess.run(['bash','/home/claude/scripts/k.sh',v],capture_output=True,text=True).stdout
    n=int(re.search(r'imul rcx, rbx, (0x[0-9a-f]+)',k)[1],16)
    T=f'Element_{v}'
    e=f'''// The element: {n:#x} bytes, with its own copy, move and destruction.
struct {T}
{{
    unsigned long long a[{n//8:#x}];

    {T}({T}&& tOther);   // 0x{int(mv,16):016X}
    {T}(const {T}& tOther);   // 0x{int(cp,16):016X}
    ~{T}();   // 0x{int(dt,16):016X}
}};

'''
    w(v,'a0',(s[:a]+e+s[b:]).replace('Inner_1404B0A80',T).replace('000000014084E050',f'{int(v,16):016X}'))
