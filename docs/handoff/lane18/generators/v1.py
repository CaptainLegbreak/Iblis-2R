from atom import w,W
s=open('/home/claude/iblis-2r/queue/matched/1408BF550/candidate.cpp').read()
a=s.index("struct IAllocator_415AEB00\n"); b=s.index("// The standard allocator with")
F={'1408C46A0':(0x148,'1408B7500','1408C5750','1405A1CA0'),'1408C42D0':(None,'1408B70E0','1408C5930','1408B7170'),'1406FE9D0':(None,'1401B01C0','1406FC850','1401B0260')}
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
    w(v,'a0',(s[:a]+e+s[b:]).replace('Inner_14051EDB0',T).replace('00000001408BF550',f'{int(v,16):016X}'))
