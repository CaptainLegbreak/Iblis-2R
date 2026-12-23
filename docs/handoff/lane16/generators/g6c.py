import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g6b
def gen():
    d=dict(g6b.gen())
    for k in('10','20'):
        s=d[k]
        yield k+'bool',s.replace('Tag_1410D8860 tTag','bool bForce').replace('Tag_1410D8860()','false').replace('struct Tag_1410D8860 {};\n','')
