# wrap.py VA: the element as a record holding the moved object as its first member, or forwarding in other ways
import sys,re,subprocess
v=sys.argv[1]; b=open(f'/home/claude/iblis-2r/work/{v}/cr.cpp').read()
E=re.search(r'class std::allocator<(\w+)>',b)[1]
i=b.index('// The standard allocator'); head,tail=b[:i],b[i:]
W={
'member':f'struct Holder\n{{\n    {E} t;\n    Holder(const Holder&) = default;\n    Holder(Holder&&) = default;\n}};\n',
'member user':f'struct Holder\n{{\n    {E} t;\n    Holder(const Holder& o) : t(o.t) {{}}\n    Holder(Holder&& o) : t(static_cast<{E}&&>(o.t)) {{}}\n    ~Holder() {{}}\n}};\n',
'base':f'struct Holder : {E}\n{{\n    Holder(const Holder&) = default;\n    Holder(Holder&&) = default;\n}};\n',
'base user':f'struct Holder : {E}\n{{\n    Holder(const Holder& o) : {E}(o) {{}}\n    Holder(Holder&& o) : {E}(static_cast<{E}&&>(o)) {{}}\n}};\n',
'cast':f'struct Holder\n{{\n    void* a[sizeof({E}) / 8];\n    Holder(const Holder& o) {{ ::new ((void*)this) {E}(reinterpret_cast<const {E}&>(o)); }}\n    Holder(Holder&& o) {{ ::new ((void*)this) {E}(reinterpret_cast<{E}&&>(o)); }}\n    ~Holder() {{ reinterpret_cast<{E}*>(this)->~{E}(); }}\n}};\n',
'member mv':f'struct Holder\n{{\n    {E} t;\n    Holder(const Holder& o) : t(o.t) {{}}\n    Holder(Holder&& o) : t(std::move(o).t) {{}}\n}};\n',
'two':f'struct Inner_ {{ {E} t; }};\nstruct Holder\n{{\n    Inner_ t;\n}};\n',
}
L=[];X=[]
for k,w in W.items():
    t2=re.sub(r'\b%s\b'%E,'Holder',tail); L.append(k); X.append(head+w+t2)
open(f'/home/claude/s/en_{v}.py','w').write('LAB=%r\nTEXTS=%r\n'%(L,X))
print(v,subprocess.run(['qz',v,f'/home/claude/s/en_{v}.py','9'],capture_output=True,text=True).stdout[:900])
