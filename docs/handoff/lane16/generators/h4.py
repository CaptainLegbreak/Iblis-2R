import sys; sys.path.insert(0,'/root/s/tx'); import h3,h1
def gen():
    for l,s in list(h3.gen())+[('A',dict(h1.gen())['0000'])]:
        s='// iblis: std:c++20\n'+s
        yield l+'.0',s
        t=s.replace('    if (nTypeId == TypeId_140EB8D90())\n','    if (nTypeId == TypeId_140EB8D90()) [[unlikely]]\n')
        assert t!=s
        yield l+'.1',t
