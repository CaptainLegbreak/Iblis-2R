import sys; sys.path.insert(0,'/root'); import bt
for a,t in bt.dis('0x'+sys.argv[1]): print('+%x %s'%(a,t))
