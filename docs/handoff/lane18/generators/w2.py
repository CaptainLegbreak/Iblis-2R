from atom import w,W
s=open('/home/claude/iblis-2r/queue/matched/1403C6BE0/candidate.cpp').read()
a=s.index("struct Element_1403C6BE0"); b=s.index("inline void CopyRange")
def mk(v,n,el,virt=0):
    t=(s[:a]+el.replace('V',v)+"\n"+s[b:]).replace('1403C6BE0',v)
    if virt:
        x="        auto pfnAlloc = pAllocator->pVtbl->Alloc;\n"; assert x in t
        t=t.replace(x,"").replace("pfnAlloc(","pAllocator->pVtbl->Alloc(")
    w(v,n,t)
for virt in(0,1):
    mk('1409E92B0',f'b{virt}',"struct Block_V\n{\n    float a[4];\n};\nstruct Element_V\n{\n    Block_V a[2];\n};\n",virt)
    mk('14050CF60',f'b{virt}',"struct Block_V\n{\n    float a[4];\n};\nstruct Element_V\n{\n    Block_V a[8];\n};\n",virt)
