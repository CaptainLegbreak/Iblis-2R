# lp.py VA NAMESUB file: put one labelled empty loop at each statement place in turn, print the best scores
import sys,re,subprocess,os
va,nm,f=sys.argv[1:4]
s=open(f).read().splitlines(1); P={'o':'for (int nOnce = 1; nOnce; --nOnce) {}\n','n':'for (int nNone = 0; nNone < 0; ++nNone) {}\n'}
d='/root/x/lp/'+va; os.makedirs(d,exist_ok=True)
for x in os.listdir(d): os.remove(d+'/'+x)
depth=0; fs=[]
infn=False; b=os.path.basename(f)[:-4]
for i,l in enumerate(s):
    t=l.strip()
    if re.match(r'\s{4,}\S.*;\s*(//.*)?$',l) and not re.match(r'\s*(char|int|unsigned|void|bool|const|float|long)[^=(]*(\[.*\])?;',l) and 'virtual' not in l and '(' not in t.split(' ')[0]+'' or t.startswith('return') or t=='++i;':
        for k,p in P.items():
            if t.startswith('return') and not s[i-1].strip().endswith(('{',';','}')): continue
            for w,at in (('b',i),('a',i+1)):
                if w=='a' and (t.startswith('return') or not s[i-1].strip().endswith(('{',';','}'))): continue
                n=f'{d}/{b}_{k}{i:03d}{w}.cpp'; open(n,'w').write(''.join(s[:at])+'        '+p+''.join(s[at:])); fs.append(os.path.basename(n))
q=[fs[j::3] for j in range(3)]
ps=[subprocess.Popen(['timeout','100','python3','/root/vv.py',va,nm]+x,cwd=d,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,text=True) for x in q if x]
r=[]
for p in ps:
    for l in p.communicate()[0].splitlines():
        m=re.match(r'(\S+) \((\d+), (\d+)',l)
        if m: r.append((int(m[2]),int(m[3]),m[1]))
r.sort(); print(len(fs),'tried',len(r),'built'); print(*r[:6],sep='\n')
