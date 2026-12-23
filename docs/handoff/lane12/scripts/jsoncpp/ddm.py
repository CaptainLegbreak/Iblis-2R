# ddm.py VA VER N : difference between the module's own compile and the image
import sys,pickle,re,difflib; sys.path.insert(0,'/root'); import bt
va,ver,n=sys.argv[1:4]; r=[x for x in pickle.load(open('/root/x/ft/%s.res'%ver,'rb')) if x[0].endswith(va)][0]
A,l=bt.code('/root/x/ft/%s/%s.obj'%(ver,r[4]),va,lambda q:q==r[5]); B=bt.dis('0x'+va)
z=lambda t:re.sub(r'^(j\w+) .*',r'\1',bt.nz(t)); a=[z(t) for _,t in A]; b=[z(t) for _,t in B]; k0=0
print(r[:9])
for op,i,j,k,m in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
    if op!='equal':
        print('%-60s | %s'%(' ; '.join('+%x %s'%x for x in A[i:j][:6]),' ; '.join('+%x %s'%x for x in B[k:m][:6]))); k0+=1
        if k0>=int(n): break
