# approved_args.json: {callee: [indices]} from the reviewed table at a given commit (the entries I have accepted).
import json, subprocess, sys
root, rev = sys.argv[1:3]
d = json.loads(subprocess.run(['git','-C',root,'show',rev+':build/ltcg_dropped_args.json'],capture_output=True,text=True,check=True).stdout)['callees']
json.dump({k: v['dropped'] for k, v in d.items()}, open('/home/claude/approved_args.json','w'), indent=0)
print(len(d), sum(len(v['dropped']) for v in d.values()))
