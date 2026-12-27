"""tidy.py src VA: drop what the compiled function doesn't use from a draft; keeps it only if still EQUAL."""
import re,sys,os
import gen
def blocks(t):
    out=[]
    for m in re.finditer(r'^namespace (dbg_[0-9A-F]{9}) \{\n',t,re.M):
        try: e=gen.closing(t,m.end()-2)
        except gen.Bad: 
            continue
        out.append((m.start(),e,m[1]))
    return out
def tidy(t):
    t=re.sub(r'^[ \t]*if \([^\n]*\)\n[ \t]*\{\s*\}\n(?!\s*else)','',t,flags=re.M)
    while True:
        n=t; B=blocks(t)
        for a,e,x in reversed(B):
            if x+'::' not in t[:a]+t[e:]: t=t[:a]+t[e:].lstrip('\n')
        # one-line wrappers nobody calls
        B=blocks(t); cut=[]
        segs=[]; p=0
        for a,e,x in B: segs.append((p,a,None)); segs.append((a,e,x)); p=e
        segs.append((p,len(t),None))
        def used(nm,a0,e0,a,e,x):
            z=t[a:a0]+t[e0:e] if x else t[:a0]+t[e0:]
            return re.search(r'(?<![\w])'+nm+r'\b',z) or (x and re.search(x+'::'+nm+r'\b',t[:a]+t[e:]))
        for a,e,x in segs:
            s=t[a:e]
            for m in re.finditer(r'^static __forceinline [^\n]*?(\w+)\([^\n]*\{[^\n]*\}\n',s,re.M):
                h=re.match(r'static __forceinline ([^{]*?)\{',m[0]); 
                nm=re.findall(r'(\w+)\s*\(',h[1])
                if not nm: continue
                nm=nm[0]
                
                if not used(nm,a+m.start(),a+m.end(),a,e,x): cut.append((a+m.start(),a+m.end()))
            for m in re.finditer(r'^(?!static|typedef|using|struct|class|enum|namespace|template|friend|return)[A-Za-z_][^\n;{}=()]*?\b(\w+)\([^\n;{}]*\);[^\n]*\n(?://[^\n]*iblis: differs[^\n]*\n)?|^extern [^\n;{}()]*?(\w+)(?:\[\w*\])?;[^\n]*\n(?://[^\n]*iblis: differs[^\n]*\n)?',s,re.M):
                nm=m[1] or m[2]; 
                if not used(nm,a+m.start(),a+m.end(),a,e,x): cut.append((a+m.start(),a+m.end()))
        for a,e in sorted(set(cut),reverse=True): t=t[:a]+t[e:]
        if t==n: break
    # types nobody names
    while True:
        n=t
        for m in reversed(list(re.finditer(r'^struct (\w+);\n',t,re.M))):
            if len(re.findall(r'\b'+m[1]+r'\b',t))==1: t=t[:m.start()]+t[m.end():]
        for m in reversed(list(re.finditer(r'^(?:#pragma pack\(push[^\n]*\n)?struct (\w+)\n\{\n(?:[^{}]*)\n\};\n(?:#pragma pack\(pop\)\n)?',t,re.M))):
            r=t[:m.start()]+t[m.end():]
            if not re.search(r'\b'+m[1]+r'\b',re.sub(r'^struct \w+;\n','',r,flags=re.M)): t=r
        if t==n: break
    t=re.sub(r'\n{3,}','\n\n',t)
    return t
if __name__=='__main__':
    import near
    for v in sys.argv[1:]:
        p=f'fin/{v}.cpp'; s=open(p).read(); t=tidy(s)
        if t!=s:
            open(p,'w').write(t); r=near.cmp(p,v)[0]
            if r!='EQUAL': open(p,'w').write(s)
            print(v,len(s),len(t),r)
