# pbone.py VA : protobuf_AssignDesc with oneofs -> work/VA/pb.cpp ; oneof ctor as in 0x1411C6390, pool pointer file-local
import sys,re,os
sys.path.insert(0,'contrib/families/pbassign')
src=open('contrib/families/pbassign/gen_assign.py').read()
src=src.replace("os.path.dirname(os.path.abspath(__file__))","'contrib/families/pbassign'")
va=int(sys.argv[1],16)
# oneof tables: stores into the static table
src=src.replace("ev=[e for e in ev if e[0] not in(0x141F2E6B8,0x141F2E780)]","""ev0=ev; ev=[e for e in ev if e[0] not in(0x141F2E6B8,0x141F2E780)]
tabs={N[0x20][1]:N for N in news if 0x18 in N}
ev=[e for e in ev if not any(t<=e[0]<t+0x60 for t in tabs)]
""")
src=src.replace("    N=news[v[1]]\n","    N=news[v[1]]\n    if 0x18 in N: return oneof_(N)\n")
src=src.replace("def new_(v,sep=0):","""one=[]
def table(t):
    d={}
    lim=min([u-t for u in tabs if u>t]+[0x60])
    J=list(I)
    regs={}
    for n,i in enumerate(J):
        m=re.match(r'(\\w+), xmmword ptr \\[rip',i.op_str)
        if i.mnemonic=='movdqa' and m: regs[m[1]]=[int.from_bytes(img.rd(ref(i)+4*q,4),'little') for q in range(4)]
        if i.mnemonic=='movdqu' and 'rip' in i.op_str.split(',')[0]:
            a=ref(i)-t
            r=i.op_str.split(', ')[1]
            if 0<=a<lim and r in regs:
                for q in range(4): d[a//4+q]=regs[r][q]
        m=re.match(r'dword ptr \\[rip .*\\], (0x\\w+|\\d+)$',i.op_str)
        if i.mnemonic=='mov' and m and 0<=ref(i)-t<lim: d[(ref(i)-t)//4]=int(m[1],0)
    return d
def oneof_(N):
    t=N[0x20][1]; d=table(t); k=min(d); off=[d.get(q) for q in range(max(d)+1)]
    # the last elements are the oneof fields' offsets in the message, not in the default instance: they repeat the message's layout
    n=len(one); H='%X'%va; own='%s_%d'%(H,n); inst=N[0x18][1]
    print('table %X'%t,off)
    iname=decl(inst,'void*')
    # fields 0,8,16.. of the default instance until the value falls back; the rest are offsets in the message
    z=0
    while z<len(off) and (off[z] is None or z==0 or off[z-1] is None or off[z]>off[z-1]): z+=1
    fo=off[:z]; fm=off[z:]
    S='struct DefaultOneof_%s\\n{\\n'%own; c=0
    for o in fo:
        if o is None: continue
        if o>c: S+='    char unk0x%02X[0x%X];\\n'%(c,o-c)
        S+='    const void* p%02X;                                // 0x%02X\\n'%(o,o); c=o+8
    S+='};\\n'
    if fm:
        S+='struct MessageOf_%s\\n{\\n'%own; c=0
        for o in sorted(set(fm)):
            if o>c: S+='    char unk0x%02X[0x%X];\\n'%(c,o-c)
            S+='    void* p%02X;                                      // 0x%02X\\n'%(o,o); c=o+8
        S+='};\\n'
    decls.append(S)
    rows=['DEFAULT_ONEOF_FIELD_OFFSET(reinterpret_cast<const DefaultOneof_%s*>(%s), p%02X)'%(own,iname,o) if o is not None else '0' for o in fo]+['MESSAGE_FIELD_OFFSET(MessageOf_%s, p%02X)'%(own,o) for o in fm]
    f0=[q for q,o in enumerate(off) if o is not None][0]
    rows[f0]='RuntimeOffset(%s)'%rows[f0]
    if any(o is None for o in off): body.append('    // the leading offsets are 0 here: the compiler keeps them in initialised data, and the image holds zeros there, so they are not known\\n')
    body.append('    static const int g_%016X[%d] = {\\n%s    };\\n'%(t,len(off),''.join('        %s,\\n'%r for r in rows)))
    de=decl(N[8][1],'void*'); f=decl(N[0x10][1],'void*'); one.append(t)
    return 'GeneratedMessageReflection_140712050(\\n        (const Descriptor_140712050* const&)%s, (Message_140712050* const&)%s, g_%016X, 0x%X, 0x%X, %d,\\n        reinterpret_cast<const void* const&>(%s), 0x%X, 0x%X)'%(de,f,t,imm(N[0x28]),imm(N[0x30]),sg(imm(N[0x34])),iname,imm(N[0x2c]),imm(N[0x38]))
def new_(v,sep=0):""")
src=src.replace("DescriptorPool_140712050::generated_pool(), sub_0000000140A69D80(), 0x%X)'","0x%X)'").replace("        (const Descriptor_140712050* const&)%s, (Message_140712050* const&)%s, (const int*)%s, 0x%X, 0x%X, %d,\\n        0x%X)'","        (const Descriptor_140712050* const&)%s, (Message_140712050* const&)%s, (const int*)%s, 0x%X, 0x%X, %d, 0x%X)'")
src=src.replace("    else:\n        body.append('    %s = (void*)%s;","    elif k+1<len(ev) and ev[k+1][1][0]=='new' and news[ev[k+1][1][1]][8][1]!=g:\n        x=new_(ev[k+1][1]); body.append('    GeneratedMessageReflection_140712050* pReflection%d = new %s;\\n    %s = (void*)%s;\\n    %s = pReflection%d;\\n'%(k,x,decl(g,'void*'),desc(v),decl(ev[k+1][0],'void*'),k)); k+=2; continue\n    else:\n        body.append('    %s = (void*)%s;")
src=src.replace("open('work/%X/candidate.cpp'%va,'w').write(s)","open('work/%X/pb.cpp'%va,'w').write(fix(s))")
R=open('/home/claude/iblis-2r/work/1411C6390/c.cpp').read()
def fix(s):
    # the head (allocator, log message, reflection) of the solved form
    a=R.index('// protobuf_AddDesc of the file.'); b=s.index('// protobuf_AddDesc of the file.')
    h=R[:a].replace('1411C6390','%X'%va).replace('g_0000000141E0FB90','default_instance_')
    t=s[b:]
    mac=R[R.index("// the offsets of a message's fields"):R.index('struct Message_1411C6390')]
    m="// the messages' descriptors, reflections, default instances and field offsets\n"
    t=t.replace(m,mac+m)
    t=t.replace('DescriptorPool_140712050::generated_pool()->FindFileByName(','pool->FindFileByName(').replace('    const FileDescriptor_140712050* file = ','    const DescriptorPool_140712050* pool = DescriptorPool_140712050::generated_pool();\n    const FileDescriptor_140712050* file = ')
    s=h+t
    e=alls.get('0x%016X'%add)
    if e: s=re.sub(r'\bsub_%016X\b'%add,e['name'],s)
    mk='struct GeneratedMessageReflection_140712050\n'
    s=s.replace(mk,'''// The first offset of a oneof's table. In the original build the table is filled at run time; our compiler folds it to constants.
// non-original: the barrier stops that and leaves no code.
__forceinline int RuntimeOffset(int nOffset)
{
    _ReadWriteBarrier();
    return nOffset;
}

'''+mk,1)
    s=s.replace('#line 1','#line 1') 
    NS='const ::google::protobuf::internal::GeneratedMessageReflection*'
    s=s.replace('struct GeneratedMessageReflection;\n','namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }\n')
    s=s.replace('extern :: const google :: protobuf :: internal :: GeneratedMessageReflection* ','extern '+NS+' ')
    for m in set(re.findall(r'extern %s (\w+);'%re.escape(NS),s)): s=re.sub(r'(\n    %s = )(new |pReflection)'%m,lambda q:q[1]+'(%s)'%NS+q[2],s); s=s.replace('        %s = new (pMemory)'%m,'        %s = (%s)new (pMemory)'%(m,NS))
    s=s.replace('void sub_000000014005F130(void* pOwner, void* pData, __int64 nCount);','struct String_140035890;\nString_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);')
    s=s.replace('sub_000000014005F130((void*)&message_, (void*)szText, (__int64)(N - 1));','sub_000000014005F130(reinterpret_cast<String_140035890*>(&message_), szText, N - 1);')
    s=s.replace('g_0000000141F2E6B8;','g_DefaultAllocator;').replace('g_0000000141F2E780;','g_pAllocator;'); s=re.sub(r'\bg_0000000141F2E6B8\b','g_DefaultAllocator',s); s=re.sub(r'\bg_0000000141F2E780\b','g_pAllocator',s)
    return s
exec(compile(src,'gen_assign','exec'))
