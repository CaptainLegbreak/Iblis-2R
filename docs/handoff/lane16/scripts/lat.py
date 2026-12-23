import sys; sys.path.insert(0,'/root/scripts'); sys.path.insert(0,'/root/s/perm'); import perm,score,seqf,os,re
va,p=sys.argv[1:3]; T=score.Target('0x'+va); d='/root/s/pv/lat'; os.makedirs(d,exist_ok=True); q=d+'/a.cpp'; open(q,'w').write(open(p).read())
a=seqf.asm(T,q,perm.compile_units([q])[q],score.markers(q)).split('\n')
k=[i for i,x in enumerate(a) if x.startswith('call')]
print('\n'.join(a[k[0]:k[0]+16])); 
j=[i for i,x in enumerate(a) if x.startswith('inc') or re.match(r'lea (r\w+), \[\1 \+ 1\]',x)][0]; print('..'); print('\n'.join(a[j-6:j+8]))
