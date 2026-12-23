import json,os,sys
R=sys.argv[1]; F=json.load(open(R+'/build/functions.json'))['functions']; m={int(v,16) for v in os.listdir(R+'/queue/matched') if v!='.gitkeep'}
tot=sum(r[1] for r in F if isinstance(r[1],int)); ver=sum(r[1] for r in F if int(r[0],16) in m); game=sum(r[1] for r in F if r[2] not in('middleware','protected','missing'))
gv=sum(r[1] for r in F if int(r[0],16) in m and r[2] not in('middleware','protected','missing'))
print('verified',len(m),'share of all code %.2f%%'%(100*ver/tot),'game code %.2f%%'%(100*gv/game),'waiting',len([v for v in os.listdir(R+'/queue/submitted') if v!='.gitkeep']))
