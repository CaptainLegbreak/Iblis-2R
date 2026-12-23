import itertools,sys; sys.path.insert(0,'/root/s/tx'); import g7,g7c
def gen():
    s=dict(g7c.gen())['ainl']
    d=dict(g7c.gen())['anoneuns0']
    for n,x in(('inl',s),('none',d)):
        i=x.index('__declspec(noinline) bool'); j=x.index('{\n',i); k=x.index('\n}\n',j)
        yield n+'.pure',x[:j]+'{\n    return tText.pShared != nullptr && tView.nLength > 3;'+x[k:]
        yield n+'.static',x.replace('__declspec(noinline) bool','static __declspec(noinline) bool')
        yield n+'.spure',(x[:j]+'{\n    return tText.pShared != nullptr && tView.nLength > 3;'+x[k:]).replace('__declspec(noinline) bool','static __declspec(noinline) bool')
        yield n+'.nofun',x.replace('#pragma function(memcmp)\n','')
        yield n+'.noalias',x.replace('__declspec(noinline) bool','__declspec(noinline) __declspec(noalias) bool')
