from full3 import *
# joins written with a free operator, as 0x140F07000 shows the original's (result, left, right in rcx, rdx, r8)
def shlall(t,inl='inline'):
    ST={}
    def strip(m):
        S=m.group(1); body=m.group(0); 
        def w(q):
            ST.setdefault(S,[]).append((q.group(1),q.group(2))); return ''
        return re.sub(r'(?:    // [^\n]*\n)?    %s With\(const (\w+)& tOther\) const\n(    \{\n.*?\n    \})\n'%S,w,body,flags=re.S)
    t=re.sub(r'struct (?:alignas\(\d+\) )?(\w+)(?: : Settings)?\n\{\n.*?\n\};\n',strip,t,flags=re.S)
    ops=''
    for S,l in ST.items():
        for o,b in l:
            b=re.sub(r'^    ','',b,flags=re.M).replace('*this','tFirst').replace('tOther','tSecond')
            ops+='// Settings joined with others, as a new object.\n%s %s operator<<(const %s& tFirst, const %s& tSecond)\n%s\n\n'%(inl,S,S,o,b)
    i=t.index('// Registers the class with'); h=t[:i]+ops; b=t[i:]
    def close(s,j):
        d=0;q=False
        while 1:
            c=s[j]
            if q:
                if c=='\\': j+=1
                elif c=='"': q=False
            elif c=='"': q=True
            elif c=='(': d+=1
            elif c==')':
                d-=1
                if d==0: return j
            j+=1
    while '.With(' in b:
        j=b.index('.With('); k=close(b,j+5); b=b[:j]+' << '+b[j+6:k]+b[k+1:]
    return h+b
if __name__=='__main__':
    import hBBD2
    for V,b in [(0x140F9DAF0,builder(0x140F9DAF0)),(0x140F77E50,builder(0x140F77E50)),(0x140FBBD50,hBBD2.b),(0x140F78250,builder(0x140F78250)),(0x1407E8C50,builder(0x1407E8C50))]:
        L=[]
        for n,t in vs(b,((),('-e',))):
            if 'cur' in n or 'ter r1' in n or 'ter r7' in n:
                L.append((n+' 0',t))
                for inl in('inline','__forceinline'): L.append((n+' '+inl,shlall(t,inl)))
        run(V,L,'sh',top=5,show=1)
