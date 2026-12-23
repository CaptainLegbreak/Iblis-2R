# sentback.py 'verify: N matched, M rejected' : what that batch sent back, whose it was, and why (checked again against the tree as it is now)
import json,subprocess,os,sys,re
sys.path.insert(0,'/tmp/boardrepo/tools'); os.chdir('/tmp/boardrepo')
g=lambda *a: subprocess.run(['git','-C','/tmp/boardrepo']+list(a),capture_output=True,text=True).stdout
import consistency
os.makedirs('/home/claude/chk/c',exist_ok=True); h=g('log','--since=3.hours','--grep',sys.argv[1],'--format=%h').split()[-1]; par=h+'~1'
names=lambda f,*d: {l.split('/')[2] for l in g('show',h,'--name-only','--no-renames','--format=',*d,'--',f).splitlines()}
for v in sorted(names('queue/submitted','--diff-filter=D')-names('queue/matched')):
    r=json.loads(g('show','%s:queue/submitted/%s/result.json'%(par,v)) or '{}'); x=json.loads(g('show','%s:queue/attempted/%s/history.json'%(h,v)) or '[{}]')[-1]
    p='/home/claude/chk/c/%s.cpp'%v; open(p,'w').write(g('show','%s:queue/submitted/%s/candidate.cpp'%(par,v)))
    try: pr=consistency.check(p,'0x%016X'%int(v,16))
    except Exception as e: pr=[repr(e)]
    print(v,r.get('chat'),'|',str(x.get('last_problem'))[:130] if 'the bytes are equal, but' not in str(x.get('last_problem')) else '',re.sub(r'\s+',' ',pr[0])[:260].replace('; use that prototype, or say why it must differ with `// iblis: differs <reason>` on the next line','') if pr else '(agrees now)')
