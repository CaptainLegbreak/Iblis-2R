# merge.py A.cpp GAPVA B.cpp OUT : put B's gap opener (defined, not inlined) into A, which calls it as sub_<GAPVA>
import sys,re
A,gv,B,O=sys.argv[1:]; a=open(A).read(); b=open(B).read()
va=re.search(r'struct Vector_(\w+)\n',a)[1]; vb=re.search(r'struct Vector_(\w+)\n',b)[1]
b=b.replace('_'+vb,'_'+va)
body=b[b.index('// 0x0000000'+gv):].replace('InsertGap(','sub_0000000%s('%gv)
cls=re.search(r'struct Vector_%s\n\{(.*?)\n\};'%va,b,re.S)[1]
fn=[m for m in re.findall(r'    static __forceinline .*?\n    \}\n|    static __forceinline [^\n]*\}\n',cls,re.S)]
name=lambda f:re.search(r'(\w+)\(',f)[1]
have=set(re.findall(r'(\w+)\(',re.search(r'struct Vector_%s\n\{(.*?)\n\};'%va,a,re.S)[1]))
add=''.join(f for f in fn if name(f) not in have)
d=re.search(r'    Gap_%s sub_0000000%s\(Item_%s\* pWhere\);   // 0x0000000%s\n'%(va,gv,va,gv),a); assert d
a=a.replace(d[0],add+d[0].replace('    Gap_','    __declspec(noinline) Gap_',1).split('   //')[0]+'\n')
i=a.index('\n// 0x0000000'+va); a=a[:i]+'\n'+body.rstrip()+'\n'+a[i:]
open(O,'w').write(a)
