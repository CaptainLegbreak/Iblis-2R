# zero_args.py VA FILE : pass 0 for the arguments the image drops, all and one callee at a time; compare with match.py's removal
import sys,json,re,os,subprocess; sys.path.insert(0,'/root/ftdl'); sys.path.insert(0,'/root'); import plan
va,p=sys.argv[1:3]; s=open(p).read()
R={int(k,16):v for k,v in json.load(open('/home/claude/iblis-2r/build/ltcg_proved_args.json'))['callees'].items()}
def calls(s,n,ix):
    o='';i=0
    for m in re.finditer(r'\b%s\s*\('%n,s):
        if m.start()<i: continue
        j=m.end(); d=1; a=[j]
        while d:
            c=s[j]; d+=c in'([{'; d-=c in')]}'
            if c==',' and d==1: a.append(j+1)
            j+=1
        a.append(j)
        if s[j:j+1]==';' and re.search(r'(^|\n)[\w \*]*[\w\*] \*?$',s[max(0,m.start()-60):m.start()]) or s[j:].lstrip()[:1]=='{' : o+=s[i:j]; i=j; continue
        o+=s[i:a[0]]
        for k in range(len(a)-1): o+=(' 0'+(',' if k<len(a)-2 else ' )')) if k in ix else s[a[k]:a[k+1]]
        i=j
    return o+s[i:]
T=[t for t in sorted(set(plan.targets(va))) if t in R]; t=s
for a in T: t=calls(t,'sub_%016X'%a,R[a])
os.makedirs('/home/claude/iblis-2r/work/'+va,exist_ok=True); open('/home/claude/iblis-2r/work/%s/candidate.cpp'%va,'w').write(t)
print(va,sum(x!=y for x,y in zip(s.split('\n'),t.split('\n'))),'lines changed')
