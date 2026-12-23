import sys,re,os,json
sys.path.insert(0,'/root/scripts'); import objcmp
Q='/home/claude/iblis-2r/queue/'
M=set(os.listdir(Q+'matched')); S=set(os.listdir(Q+'submitted')); A=set(os.listdir(Q+'attempted'))
out=[]; st={}
for f in json.load(open('/home/claude/iblis-2r/build/functions.json'))['functions']:
    va=f[0][2:].lstrip('0'); o=objcmp._off(int(va,16))
    if o is None: continue
    b=objcmp._d[o:o+64]; i=0; sl=[]
    while b[i] in (0x48,0x4c) and b[i+1]==0x89 and (b[i+2]&0xc7)==0x44 and b[i+3]==0x24: sl.append((b[i+2]>>3&7,b[i+4])); i+=5
    while b[i] in (0x40,0x41) or 0x50<=b[i]<=0x57: i+=1 if 0x50<=b[i]<=0x57 else 2
    if b[i:i+3]==b'\x48\x83\xec': i+=4
    elif b[i:i+3]==b'\x48\x81\xec': i+=7
    else: continue
    if b[i:i+3]!=b'\x48\x8b\x05': continue
    if tuple(x[1] for x in sl if x[0] in(3,5,6,7))!=(16,24,32): continue
    s='matched' if va in M else 'submitted' if va in S else f[2]
    st[s]=st.get(s,0)+1
    if s not in('matched','submitted') and f[2] not in('middleware','protected','missing','fragment'): out.append('0x%s %d %s'%(va,f[1],'attempted' if va in A else 'untried'))
print(st,len(out)); open('/mnt/project-files/d2r/lane16/gs-homeslot-list.txt','w').write('# open functions with a stack cookie that save three registers at +0x10, +0x18, +0x20 (VA, size, state). Not checked one by one:\n# those with one register parameter come out right as they are; the question is the ones with two or more.\n'+'\n'.join(out)+'\n')
