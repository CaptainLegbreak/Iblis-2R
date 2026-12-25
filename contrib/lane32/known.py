# known.py VA.. : bodies of other functions in the unit: take the structs (and body) that their verified source has now
import re,sys,os
ST=re.compile(r"^struct (\w+)(?: *: *[^\n{]+)?\n\{\n.*?\n\};\n",re.M|re.S)
Q='/home/claude/iblis-2r/queue/'
for v in sys.argv[1:]:
    p='work/%s/candidate.cpp'%v; s=open(p).read(); o=s; ch=[]
    for m in re.finditer(r"^// 0x0*(1[45][0-9A-F]{7})\s*\n(static |namespace |__declspec|\w)",o,re.M):
        k=m[1]
        if k==v: continue
        f=next((Q+q+'/%s/candidate.cpp'%k for q in ('matched','submitted') if os.path.exists(Q+q+'/%s/candidate.cpp'%k)),None)
        if not f: continue
        t=open(f).read()
        d={x[1]:x[0] for x in ST.finditer(t)}
        # the part of the unit that belongs to the body: its namespace, or the whole unit
        a=o.rfind('\nnamespace Known_%s'%k,0,m.start()); 
        if a>=0:
            e=o.index('\n}\n',m.end()); seg=o[a:e]
        else: seg=None
        for x in ST.finditer(seg if seg else o):
            if x[1] in d and d[x[1]]!=x[0] and re.sub(r"0x[0-9A-Fa-f]+|\s|//[^\n]*","",d[x[1]])==re.sub(r"0x[0-9A-Fa-f]+|\s|//[^\n]*","",x[0]):
                if x[0] in s: s=s.replace(x[0],d[x[1]]); ch.append(k+':'+x[1])
    if s!=o: open(p,'w').write(s); print(v,*ch)
