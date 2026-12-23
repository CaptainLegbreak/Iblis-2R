import re,itertools
t=open('/root/s/base/140183680.cpp').read()
i=t.index("Iterator_140183680 Find2("); j=t.index("struct Slot_140183680"); h,f,e=t[:i],t[i:j],t[j:]
VARS=['pp','nCount','ppNode','pNode']
def unw(f,keep):
    for v in VARS:
        if v in keep: continue
        f=re.sub(r'W<([^;=]*?)> %s = \{(.*?)\};'%v,r'\1 %s = \2;'%v,f); f=re.sub(r'\b%s\.v\b'%v,v,f)
    return f
def wr(f,v,ty,init):
    f2=f.replace(f"{ty} {v} = {init};",f"W<{ty}> {v} = {{{init}}};")
    if f2==f: return f
    k=f2.index(f"W<{ty}> {v} = ")+len(f"W<{ty}> {v} = {{{init}}};"); return f2[:k]+re.sub(r'\b%s\b(?!\.v)'%v,v+'.v',f2[k:])
TEXTS=[];LAB=[]
C={'cr':"const unsigned long long& n",'cp':"const unsigned long long n",'wn':None}
for k in range(5):
  for keep in itertools.combinations(VARS,k):
    g0=unw(f,keep)
    for sw in (0,1):
      g1=g0
      if sw:
        l=[x for x in g1.split('\n')]; a=next(q for q,x in enumerate(l) if ' pp = ' in x); l[a],l[a+1]=l[a+1],l[a]; g1='\n'.join(l)
      for b in ('','W','C','R'):
        g2=g1
        if b=='W': g2=wr(g1,'nBucket','unsigned long long','Hash_140183680(nKey) & (%s - 1)'%('nCount.v' if 'nCount' in keep else 'nCount'))
        if b=='C': g2=g1.replace("        if (!pFound)\n            nBucket = ","        if (pFound == nullptr)\n            nBucket = ")
        if b=='R': g2=re.sub(r"const unsigned long long& n = ([\w.]+);",r"const unsigned long long n = \1;",g1)
        TEXTS.append(h+g2+e);LAB.append(' '.join(keep)+'|sw%d|%s'%(sw,b))
