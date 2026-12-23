import re
W='// iblis: differs the original has several script functions here, as folded instances of a template would be; with one name the compiler merges their addresses\n'
TY=['void*','const void*','void*, void*','const void*, void*','void*, const void*']
import itertools
TY+=[', '.join(q) for n in range(2,7) for q in itertools.product(('void*','const void*'),repeat=n) if ', '.join(q) not in TY]
def split(s,fn,first=None):
    """gives every use after the first of (void*)&sub_fn an overload of its own"""
    d=re.search(r'(?m)^void sub_0000000%s\((.*)\);.*\n'%fn,s); sig=re.sub(r'\(\*p\w+\)','(*)',d[1]); sig=re.sub(r'\bp\w+(?=,|$)','',sig); sig=re.sub(r'\bp\d\b(?=,|$)','',sig)
    use='(void*)&sub_0000000%s'%fn; n=s.count(use)
    k=[-1]
    def f(m):
        k[0]+=1
        return '(void*)(void (*)(%s))&sub_0000000%s'%(sig if not k[0] else TY[k[0]-1],fn)
    s=re.sub(re.escape(use),f,s)
    add=''.join('void sub_0000000%s(%s);   // 0x0000000%s\n%s'%(fn,TY[i],fn,W) for i in range(n-1))
    p=s.index(d[0])+len(d[0]); 
    m=re.match(r'// iblis: differs.*\n',s[p:]); p+=len(m[0]) if m else 0
    return s[:p]+add+s[p:]

def resolve(body):
    """body with @ADDR:tag@ function references -> (prototypes, body): one overload of the name for every tag"""
    import sys; sys.path.insert(0,'/root/s/eq'); import gen_link
    refs=[]
    for m in re.finditer(r'@([0-9A-F]+):(\w*)@',body):
        if (m[1],m[2]) not in refs: refs.append((m[1],m[2]))
    order=list(dict.fromkeys(a for a,_ in refs)); pr,sig=gen_link.protos(order); lines=pr.split('\n')
    tags={a:[t for x,t in refs if x==a] for a in order}; mp={}
    for a in order:
        nm=re.search(r'\bsub_0+%s(?=\()'%a,pr)[0]; ty=[t for t in TY if t!=sig[a][1]]
        if len(tags[a])==1: mp[a,tags[a][0]]='(void*)&'+nm; continue
        k=[i for i,l in enumerate(lines) if re.search(r'\b%s\('%nm,l)][0]; add=[]
        for n,t in enumerate(tags[a]):
            mp[a,t]='(void*)(%s (*)(%s))&%s'%(sig[a][0],sig[a][1] if not n else ty[n-1],nm)
            if n: add+=['%s %s(%s);   // 0x0000000%s'%(sig[a][0],nm,ty[n-1],a),W.strip()]
        lines[k+1:k+1]=add
    return '\n'.join(lines)+'\n',re.sub(r'@([0-9A-F]+):(\w*)@',lambda m:mp[m[1],m[2]],body)
