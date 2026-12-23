# proto.py VA file : names.py, then rewrites declarations to the verified prototypes, with casts at the uses (in place)
import sys,re,subprocess
v,f=sys.argv[1:3]; R='/home/claude/iblis-2r/'; p=R+f'work/{v}/{f}.cpp'
def split(a):
    o=[];d=0;c=''
    for ch in a:
        if ch in '([{': d+=1
        if ch in ')]}': d-=1
        if ch==',' and d==0: o.append(c.strip()); c=''
        else: c+=ch
    if c.strip(): o.append(c.strip())
    return o
def norm(t): return re.sub(r'\s*\*\s*','*',re.sub(r'\s+',' ',t)).strip()
def run(): return subprocess.run(['python3','/mnt/project-files/d2r/lane13/stackroom/room_wide.py','0x'+v,'--scratch','--src',p],capture_output=True,text=True,cwd=R).stdout
subprocess.run(['python3','/root/s/namesw.py',v,f],capture_output=True)
for _ in range(3):
    o=run(); s=open(p).read(); L=s.split('\n'); done=0
    ms=re.findall(r':(\d+): function (\S+) is declared (.*?) here but (.*?) by its (?:definition|declarations)',o)
    for ln,nm,old,new in sorted(ms,key=lambda x:-int(x[0])):
        l=L[int(ln)-1]; n=nm.split('::')[-1]
        m=re.search(r'([\w:\s\*&<>]*?[\s\*&])%s\s*\((.*)\)\s*;'%re.escape(n),l)
        if not m:
            m=re.search(r'([\w:\s\*&<>]*?[\s\*&])(\w+)\s*\(((?:[^()]|\([^()]*\))*)\)\s*;\s*//\s*0x',l)
            if not m: print('skip',nm,l[:120]); continue
            n=m[2]; m=re.search(r'([\w:\s\*&<>]*?[\s\*&])%s\s*\((.*)\)\s*;'%re.escape(n),l)
        i=new.index('('); nr=norm(new[:i]); np=[norm(x) for x in split(new[i+1:-1])]
        i=old.index('('); 
        # old types from the message (normalised)
        q=re.match(r'(.*?)\((.*)\)$',old); orr=norm(q[1]); op=[norm(x) for x in split(q[2])]
        names=[(re.search(r'(\w+)$',x)[1] if re.search(r'[\s\*&](\w+)$',x) and not re.search(r'\b(int|char|short|long|unsigned|bool|float)$',x) else '') for x in split(m[2])]
        if len(np)!=len(op):
            if re.search(r'(?<![\w:])%s\s*\('%re.escape(n),'\n'.join(L[int(ln):])): print('count',nm,old,'|',new); continue
            names=(names+['']*9)[:len(np)]
        def decl(t,nme):
            if '(*)' in t: return t.replace('(*)','(*%s)'%nme,1)
            return (t+' '+nme).strip()
        orig_line=l
        nl=nr+' '+n+'('+', '.join(decl(t,a) for t,a in zip(np,names))+');'
        tail=l[m.end():]
        fw=[]
        for t in np+[nr]:
            for x in re.findall(r'\b([A-Za-z_]\w*)\b',t):
                if x not in('int','char','short','long','unsigned','bool','float','double','void','const','signed','struct','__int64','volatile') and not re.search(r'\b(struct|class|enum)\s+%s\b'%x,'\n'.join(L[:int(ln)-1])) and 'struct %s;'%x not in fw and x[0:8]!='google': fw.append('struct %s;'%x)
        L[int(ln)-1]='\n'.join(fw+[l[:m.start()]+nl+tail.replace('// iblis: differs','//')])
        # the reason line after it goes
        if int(ln)<len(L) and '// iblis: differs' in L[int(ln)]: L[int(ln)]=''
        s2='\n'.join(L[int(ln):]); out='';k=0
        for u in re.finditer(r'(?<![\w:])%s\b'%re.escape(n),s2):
            if u.start()<k: continue
            ls=s2.rfind('\n',0,u.start())+1
            if s2[ls:u.start()].lstrip().startswith('//'): continue
            out+=s2[k:u.start()]; j=u.end()
            if j<len(s2) and s2[j]=='(':
                d=1; e=j+1
                while d: d+=(s2[e]=='(')-(s2[e]==')'); e+=1
                a=split(s2[j+1:e-1]); b=[]
                for x,ot,nt in zip(a,op,np):
                    if ot!=nt and '*' in nt and x not in('nullptr','0'): x='reinterpret_cast<%s>(%s)'%(nt,x)
                    b.append(x)
                c=n+'('+', '.join(b)+')'
                if orr!=nr and '*' in orr and orr!='void*': c='reinterpret_cast<%s>(%s)'%(orr,c) if '*' in nr else c
                out+=c; k=e
            else:
                out+='reinterpret_cast<%s(*)(%s)>(%s)'%(orr,', '.join(op),n); k=j
        out+=s2[k:]; L=L[:int(ln)]+out.split('\n'); done+=1
    if not done: break
    open(p,'w').write('\n'.join(L))
o=run(); print('\n'.join(x[:330] for x in o.split('\n')[1:9] if '  data' not in x and 'bodies' not in x))
