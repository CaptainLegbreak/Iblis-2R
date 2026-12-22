# every way to nest a run of members into small structs (each struct with an explicit move constructor)
def forests(n):
    # ordered forests over leaves 0..n-1; a node is an int or a list of >=2 nodes
    from functools import lru_cache
    @lru_cache(None)
    def F(i,j):          # list of tuples of nodes covering i..j-1
        if i==j: return [()]
        out=[]
        if j==i+1: return [(i,)]
        for k in range(i+1,j):
            heads=[i] if k==i+1 else [t for t in F(i,k) if len(t)>=2]
            out+=[(h,)+r for h in heads for r in F(k,j)]
        return out+[(t,) for t in out if len(t)>=2]
    return F(0,n)
def name(f): return ''.join(str(x) if isinstance(x,int) else '('+name(x)+')' for x in f)
def off(x,mem): return mem[x][2] if isinstance(x,int) else off(x[0],mem)
def tgrp(pre,mem,post='',maxn=400,default=False,ctor=False,want=None,copy=False):
    # default: leave the move constructors implicit; ctor: give each struct a defaulted default constructor
    out={}
    for f in forests(len(mem)):
        nm=name(f); s=[pre]; cnt=[0]
        if want and nm not in want: continue
        def decl(node,base):
            if isinstance(node,int):
                t,n,o,k=mem[node]; return t,n,o-base,k
            cnt[0]+=1; me='Part%d_@'%cnt[0]; b=off(node,mem); ms=[decl(c,b) for c in node]
            x='struct %s\n{\n'%me+''.join('    %-40s// 0x%02X\n'%('%s %s;'%(t,n),o) for t,n,o,k in ms)
            if ctor or not default: x+='\n'
            if ctor and not default: x+='    __forceinline %s() = default;\n'%me
            if not default:
                bn=lambda n:n.split(' = ')[0]
                x+='    __forceinline %s(%s&& t) : '%(me,me)+', '.join('%s(%s)'%(bn(n),'t.'+bn(n) if k=='v' else 'static_cast<%s&&>(t.%s)'%(t,bn(n))) for t,n,o,k in ms)+' {}\n'
            if copy: x+='    %s(const %s& t) = default;\n'%(me,me)
            s.append(x+'};\n'); return me,'t%02X'%b,b-base,'c'
        top=[decl(c,0) for c in f]
        out[nm.replace('(','L').replace(')','J')]=''.join(s)+'struct Item\n{\n'+''.join('    %-40s// 0x%02X\n'%('%s %s;'%(t,n),o) for t,n,o,k in top)+'};\n'+post
        if len(out)>=maxn: break
    return out
if __name__=='__main__': print([len(forests(n)) for n in range(1,8)])
def ztree(vt,mv,mem,dt=1,maxn=400,want=None):
    # a class with a vtable pointer whose members start at zero, nested in every way; it is moved by building an empty one and calling mv on it
    out={}
    M=[('const void* const*','pVtbl',0,vt)]+mem
    for f in forests(len(M)):
        nm=name(f)
        if want and nm not in want: continue
        s=['extern const void* const %s[];   // 0x%s\n'%(vt,vt[2:])]; cnt=[0]
        def body(ms,me):
            L=[(n,v) for t,n,o,v in ms if v is not None]
            return ''.join('    %-40s// 0x%02X\n'%('%s %s;'%(t,n),o) for t,n,o,v in ms),'    __forceinline %s()%s {}\n'%(me,(' : '+', '.join('%s(%s)'%x for x in L)) if L else '')
        def decl(node,base):
            if isinstance(node,int): t,n,o,v=M[node]; return t,n,o-base,v
            cnt[0]+=1; me='Fields%d_@'%cnt[0]; b=off(node,M); ms=[decl(c,b) for c in node]
            a,c=body(ms,me); s.append('struct %s\n{\n%s\n%s};\n'%(me,a,c)); return me,'t%02X'%b,b-base,None
        top=[decl(c,0) for c in f]; a,c=body(top,'Message_@')
        vp=top[0][1]; x=f[0]; path=[]; n=x
        # path to the vtable pointer through the nesting
        path=''
        while not isinstance(n,int): path+='t00.'; n=n[0]
        x='''struct Message_@
{
%s
%s    void %s(Message_@* pOther);   // 0x%s
    __forceinline Message_@(Message_@&& t) : Message_@() { %s(&t); }
%s};
'''%(a,c,mv,mv[4:],mv,'    __forceinline ~Message_@() { reinterpret_cast<void (*)(Message_@*, unsigned int)>(const_cast<void*>(%spVtbl[0]))(this, 0); }\n'%path if dt else '')
        out[nm.replace('(','L').replace(')','J')]=''.join(s)+x
        if len(out)>=maxn: break
    return out
def mtree(vt,mv,mem,dt=1,maxn=400,want=None,late=None,vfirst=0):
    # like ztree, with a base part {vtable pointer, first member}: the base clears its member, the table goes in after it, then the nested rest; late = names set in the body, last
    out={}; b0=mem[0]; M=mem[1:]
    base='''extern const void* const %s[];   // 0x%s
struct Base_@
{
    const void* const* pVtbl;               // 0x00
    %-40s// 0x08

    __forceinline Base_@()%s
};
struct Kind_@ : Base_@
{
    __forceinline Kind_@() { pVtbl = %s; }
};
'''%(vt,vt[2:],'%s %s;'%(b0[0],b0[1]),' : %s(%s) {}'%(b0[1],b0[3]) if not vfirst else ' { %s = %s; }'%(b0[1],b0[3]),vt)
    for f in forests(len(M)):
        nm=name(f)
        if want and nm not in want: continue
        s=[base]; cnt=[0]
        def body(ms,me,extra=''):
            L=[(n,v) for t,n,o,v in ms if v is not None]
            return ''.join('    %-40s// 0x%02X\n'%('%s %s;'%(t,n),o) for t,n,o,v in ms),'    __forceinline %s()%s {%s}\n'%(me,(' : '+', '.join('%s(%s)'%x for x in L)) if L else '',extra)
        def decl(node,base):
            if isinstance(node,int): t,n,o,v=M[node]; return t,n,o-base,v
            cnt[0]+=1; me='Fields%d_@'%cnt[0]; b=off(node,M); ms=[decl(c,b) for c in node]
            a,c=body(ms,me); s.append('struct %s\n{\n%s\n%s};\n'%(me,a,c)); return me,'t%02X'%b,b-base,None
        top=[('Kind_@','tKind',0,None)]+[decl(c,0) for c in f]; ex=''
        if late:
            ex=''.join(' %s = %s;'%(n,v) for t,n,o,v in top if n in late)+' '; top=[(t,n,o,None if n in late else v) for t,n,o,v in top]
        a,c=body(top,'Message_@',ex)
        out[nm.replace('(','L').replace(')','J')]=''.join(s)+'''struct Message_@
{
%s
%s    void %s(Message_@* pOther);   // 0x%s
    __forceinline Message_@(Message_@&& t) : Message_@() { %s(&t); }
%s};
'''%(a,c,mv,mv[4:],mv,'    __forceinline ~Message_@() { reinterpret_cast<void (*)(Message_@*, unsigned int)>(const_cast<void*>(tKind.pVtbl[0]))(this, 0); }\n' if dt else '')
        if len(out)>=maxn: break
    return out
