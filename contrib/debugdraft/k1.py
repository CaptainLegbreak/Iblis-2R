"""k1.py out.jsonl: every draft of a function that relied on its callees' registers, drafted again with the callees' bodies"""
import sys,json,run,known,os
b={y['r']:y for y in json.load(open('best.json'))}; done=json.load(open('done.json'))
J=[(r,y['d'],T) for r,y in sorted(b.items(),key=lambda z:-z[1]['ratio']) if r not in done and known.leakof(r) for T in (80100,80101)]
print(len(J)); os.environ['WC']=os.getcwd()+'/w/k1'; run.run(J,8,int(os.environ.get('JOBS','3')),'k1',log=sys.argv[1]); print('end')
