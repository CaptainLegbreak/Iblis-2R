# info.py VA...: condensed view of a vector growth function: element construction, loops, callees with verified declarations
import sys,re,os,glob
os.chdir('/home/claude/iblis-2r'); seen=set()
for v in sys.argv[1:]:
    d=[l.split(' ',1) for l in open('/home/claude/v/'+v).read().strip().split('\n')]; t=[x[1] if len(x)>1 else '' for x in d]
    k=next(i for i,x in enumerate(t) if x=='call r9' or x=='call rdi')
    print('=====',v,'|',';'.join(x for x in t[:k] if re.match(r'imul \w+, \w+, 0x|shl rdx|shl \w+, |lea rdx, \[\w+\*|mov r8d|movups|xmm',x) or x.startswith('call'))); 
    print(re.sub(r'qword |dword ','',';'.join(t[k+1:]))[:int(os.environ.get('MAX','1500'))])
    for f in re.findall(r'call 0x(14\w{7})','\n'.join(t)):
        f=f.upper()
        if f in seen or f in('1406DC3E0','1401B4B70'): continue
        seen.add(f); p=[x for q in('matched','submitted') for x in glob.glob(f'queue/{q}/{f}/candidate.cpp')]
        if p:
            s=open(p[0]).read(); m=re.search(r'^// 0x0*%s[^\n]*\n([^\n{]*)'%f,s,re.M); print('  ',f,m and m[1][:170])
        else: print('  ',f,'OPEN')
