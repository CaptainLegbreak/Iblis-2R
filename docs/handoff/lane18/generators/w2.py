from atom import w,W
s=open('/home/claude/iblis-2r/queue/matched/14041F1B0/candidate.cpp').read()
a=s.index("struct Element_14041F1B0"); b=s.index("inline void CopyRange")
def mk(v,n,el,virt=0):
    t=(s[:a]+el.replace('V',v)+"\n"+s[b:]).replace('14041F1B0',v)
    if virt:
        x="        auto pfnAlloc = pAllocator->pVtbl->Alloc;\n"; assert x in t
        t=t.replace(x,"").replace("pfnAlloc(","pAllocator->pVtbl->Alloc(")
    w(v,n,t)
for virt in(0,1):
    mk('140A5BFA0',f'b{virt}',"struct Block_V\n{\n    float a[4];\n};\nstruct Element_V\n{\n    Block_V a[2];\n};\n",virt)
    mk('14057B970',f'b{virt}',"struct Block_V\n{\n    float a[4];\n};\nstruct Element_V\n{\n    Block_V a[8];\n};\n",virt)
