# rebase_reg.py REF : REF is a verify commit of my own loop (registry just rebuilt whole): what it doesn't list has no prototype; remember those
import json,subprocess,sys
g=lambda *a: subprocess.run(['git','-C','/tmp/boardrepo']+list(a),capture_output=True).stdout
f={int(k,16) for k in json.loads(g('show',sys.argv[1]+':build/registry.json'))['functions']}; m={int(x.split('/')[-1],16) for x in g('ls-tree','--name-only',sys.argv[1],'queue/matched/').decode().split() if not x.endswith('.gitkeep')}
open('/mnt/project-files/d2r/verifier/registry_never.txt','w').write('\n'.join('%X'%x for x in sorted(m-f))+'\n'); print('baseline',len(m-f))
