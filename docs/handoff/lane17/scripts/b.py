"""b.py VA...: compact brief (offset disassembly, callees with state, 93847/codex pointers, earlier attempts)"""
import re,sys,os
R='/home/claude/iblis-2r/'
for v in sys.argv[1:]:
    s=open(R+'work/%s/BRIEF.md'%v).read(); base=int(v,16)
    print('=====',v,re.search(r'size \| (.*?) \|',s).group(1),re.search(r'^# (.*)',s).group(1), '| '+' ; '.join(l.strip() for l in re.search(r'## Frame\s+(.*?)\n## ',s,re.S).group(1).split('\n') if 'handler' in l))
    d=re.search(r'```\n(.*?)```',s,re.S).group(1)
    tg=set(int(x,16) for x in re.findall(r'\bj\w+ 0x(\w+)',d))
    for l in d.strip().split('\n'):
        m=re.match(r'(\w{16})  (.*)',l)
        if not m: print(l); continue
        a=int(m.group(1),16); t=re.sub(r'\s+',' ',m.group(2)).strip()
        t=re.sub(r'\b(j\w+) 0x(\w+)',lambda q:'%s +%x'%(q.group(1),int(q.group(2),16)-base) if 0<=int(q.group(2),16)-base<0x4000 else q.group(0),t)
        t=re.sub(r'; (sub|g)_0*(\w+)',r'; \1_\2',t).replace('qword ptr','q').replace('dword ptr','d').replace('byte ptr','b').replace('xmmword ptr','x').replace('rip + 0x','rip+')
        t=re.sub(r'\[rip\+\w+\]','[rip]',t).replace('(no marker needed)','').replace('FOG_GetReturnAddress (hint: retail D2_ASSERT helper (Source/Include/D2Assert.h); Codex 0x00408090)','ASSERT').replace('0000000','')
        print('%s%4x %s'%('>' if a in tg else ' ',a-base,t))
    m=re.search(r'## Call graph(.*?)\n## ',s,re.S)
    if m: print('\n'.join(l for l in m.group(1).split('\n') if l.startswith('- ') and 'middleware' not in l))
    for h in re.findall(r'\n## (.*?)\n(.*?)(?=\n## |\Z)',s,re.S):
        if h[0].startswith(('D2R 93847','Iblis-Codex','Similar','Strings')) and 'No Codex counterpart' not in h[1]: print('##',h[0],h[1].strip()[:700])
    p=R+'work/%s/ATTEMPTS.md'%v
    if os.path.exists(p): print('ATTEMPTS:',open(p).read()[:1800])
