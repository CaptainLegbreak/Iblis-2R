import io,contextlib
with contextlib.redirect_stdout(io.StringIO()):
    from cb11 import *
go=cb10._go
s=open('/root/cbw1.cpp').read()
s=s.replace('void* memcpy','void* memcpy')
i=s.index('struct CallableBase_'+N)
s=s[:i]+'extern "C" int __cdecl _purecall();   // 0x000000014156F44C\n// iblis: differs the compiler declares it this way itself\n\n// The interface of the function objects a payload holds.\n'+s[i:]
gi=s.index('    struct Guard {'); ge=s.index('\n',gi)+1
G='''    // Owns the storage of a function object until the object has been constructed in it.
    struct Storage
    {
        void* pWhere;
        void* pInPlace;

        __forceinline Storage(void* p, void* pSlot) : pWhere(p), pInPlace(pSlot) {}
        __forceinline ~Storage()
        {
            if (pWhere && pWhere != pInPlace)
            {
                IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
                pAllocator->pVtbl->Free(pAllocator, pWhere);
            }
        }
        __forceinline void Release() { pWhere = nullptr; }
    };
'''
s1=(s[:gi]+G+s[ge:]).replace('Guard tGuard(pWhere)','Storage tStorage(pWhere, this)').replace('new (tGuard.p)','new (tStorage.pWhere)').replace('tGuard.p = 0','tStorage.Release()')
s2=s1.replace('tStorage.Release()','tStorage.pWhere = nullptr')
G3=G.replace('        void* pInPlace;\n','').replace('(void* p, void* pSlot) : pWhere(p), pInPlace(pSlot)','(void* p) : pWhere(p)').replace('pWhere && pWhere != pInPlace','pWhere')
s3=s1.replace(G,G3).replace('(pWhere, this)','(pWhere)')
s4=s3.replace('tStorage(pWhere)','tStorage(pWhere != this ? pWhere : nullptr)').replace('new (tStorage.pWhere)','new (pWhere)')
if __name__=='__main__':
    go([('s0',[]),],s); 
    for n,x in(('s1',s1),('s2',s2),('s3',s3),('s4',s4)): 
        go([(n,[])],x); open('/root/cbc_%s.cpp'%n,'w').write(x)
    print(open('/root/out.'+N).read()[:300])
