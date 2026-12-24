import sys,itertools; sys.path.insert(0,'/root/s/tx'); import g6b
def gen():
    d=dict(g6b.gen())
    for k in('10','20'):
        s=d[k]
        yield k+'bool',s.replace('Tag_141054590 tTag','bool bForce').replace('Tag_141054590()','false').replace('struct Tag_141054590 {};\n','')
