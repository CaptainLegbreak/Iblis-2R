# subm.py VA in out : SubMerge_<X>::sub_<X>(const void*) helpers take the verified name Message_<X>::MergeFrom(const Message_<X>&)
import sys,re,subprocess,os
v,a,b=sys.argv[1:4]; s=open(f'work/{v}/{a}.cpp').read(); env={k:x for k,x in os.environ.items() if k!='TMPDIR'}
for n in range(12):
    open(f'work/{v}/{b}.cpp','w').write(s)
    r=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',f'work/{v}/{b}.cpp'],capture_output=True,text=True,env=env).stdout
    M=set(re.findall(r'is (\w+)::MergeFrom in the verified tree',r))
    if not M: break
    for m in M:
        x=m.split('_')[-1]; k=x.lstrip('0')
        s=re.sub(r'\bSubMerge_0*%s\b'%k,m,s)
        s=re.sub(r'    void sub_0*%s\(const void\* \w+\);(.*)\n(?: *// iblis: differs called here.*\n)?'%k,r'    void MergeFrom(const %s& from);\1\n'%m,s)
        s=re.sub(r'->sub_0*%s\((.*)\);'%k,lambda q:'->MergeFrom(*(const %s*)%s);'%(m,q[1]),s)
        if len(re.findall(r'^struct %s;$'%m,s,re.M))>1: s=re.sub(r'^struct %s;\n'%m,'',s,count=1,flags=re.M)
print(v,n,' '.join(r.split('\n')[1:5])[:420])
