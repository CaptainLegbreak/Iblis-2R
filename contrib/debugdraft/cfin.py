import near,shutil,json,sys
for f in sys.argv[1:]:
  b={}
  for x in json.load(open(f)):
    if x.get('ratio',0)>=.99 and x['ratio']>b.get(x['r'],{}).get('ratio',0): b[x['r']]=x
  dn=json.load(open('done.json')); e=[]
  for r,x in b.items():
    if r in dn: continue
    p=f"/home/claude/s/rfd/fin/{r}.cpp"; shutil.copy(x['src'],p); st,o=near.cmp(p,r)
    if st!='EQUAL': st,o=near.fixmk(p,r,o)
    print(r,x['ratio'],st,o[-700:] if st!='EQUAL' else '')
    if st=='EQUAL': e.append(r)
  print('SUB',' '.join(e))
