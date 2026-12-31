# out1.py name OUT [json modes] [PH literal]: write the generated unit
import sys,json; sys.path.insert(0,'/root/pcre'); import gen as G, specs
n,o=sys.argv[1:3]; M=json.loads(sys.argv[3]) if len(sys.argv)>3 else json.load(open('/root/pcre/climb.json')).get(n,[0,0,{}])[2]
open(o,'w').write(G.gen(n,modes=M,**specs.base(n,M))[0])
