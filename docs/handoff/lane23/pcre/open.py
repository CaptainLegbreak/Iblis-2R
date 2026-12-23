import pickle,sys,os,json
R=pickle.load(open(sys.argv[1]+'/cmp.pkl','rb')); b={}
for r in R:
    if r[4] and (r[4] not in b or r[3]>b[r[4]][3]): b[r[4]]=r
q='/home/claude/iblis-2r/queue/'
tot=0;done=0
for e in json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']:
    v=int(e[0],16); k='%X'%v
    if 0x1412C4000<=v<0x14130AB70 and not os.path.exists(q+'matched/'+k) and not os.path.exists(q+'submitted/'+k):
        r=b.get(v); tot+=e[1]; done+= e[1] if r and r[3]>.9999 else 0
        print(k,e[1],'%-36s %6d %.3f'%(r[1],r[2],r[3]) if r else '-')
print(tot,done)
