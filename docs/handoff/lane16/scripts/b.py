# b.py VA... : compact disassembly + the tree's declarations of everything it references
import sys,re,subprocess,collections,os
R='/home/claude/iblis-2r/'
for va in sys.argv[1:]:
    va=va.upper().replace('0X','')
    t=open(R+'work/%s/BRIEF.md'%va).read()
    m=re.search(r'```\n(.*?)```',t,re.S).group(1)
    print('=====',va, re.search(r'\| size \|([^|]*)',t).group(1), 'handler' if 'handler' in t.lower() else '')
    base=int(va,16)
    for l in m.rstrip().split('\n'):
        a=int(l[:16],16)-base
        s=l[18:]; s=re.sub(r'\s{2,}',' ',s).replace(' ptr','').replace('qword','Q').replace('dword','D')
        s=re.sub(r'\(hint:.*','',s)
        def j(mm):
            x=int(mm.group(2),16)-base
            return mm.group(1)+' '+('+%X'%x if 0<=x<0x4000 else mm.group(2))
        s=re.sub(r'^(j\w+) (0x[0-9a-f]+)',j,s); s=re.sub(r'sub_0{7}','sub_',s)
        print('%03X %s'%(a,s))
    refs=re.search(r'## References\n(.*?)\n## ',t,re.S)
    if refs:
        print('-- refs')
        for l in refs.group(1).strip().split('\n'):
            mm=re.search(r'([0-9A-F]{16})',l)
            if not mm: print(l[:160]); continue
            v=mm.group(1)
            o=subprocess.run(['rg','-N','-I','--no-filename','-B1','// 0x%s\\s*$'%v]+[R+'queue/matched',R+'queue/submitted'],capture_output=True,text=True).stdout.split('\n')
            c=collections.Counter(re.sub(r'\s*// 0x.*','',x).strip() for x in o if '// 0x%s'%v in x)
            c.pop('',None)
            st='V' if os.path.exists(R+'queue/matched/%s'%(v.lstrip('0'))) else ' '
            print(v.lstrip('0'),st,'|',re.sub(r'^- \S+\s*','',l)[:70])
            for x,n in c.most_common(3): print('      %dx %s'%(n,x[:230]))
