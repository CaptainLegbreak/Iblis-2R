"""strided2.py: whole function in an inline template, plus preludes for the count"""
import itertools,re,sys; sys.path.insert(0,'/home/claude/scripts'); import strided
U,Q='unsigned int','unsigned long long'
def gen(va,n,pk,head,call,loop,adv=0,cname='Process'):
    for ret,ed,ct,pre in itertools.product((0,1,2),(0,1),(U,Q),range(5)):
        t=strided.one(va,n,pk,head,call,0,U,ct,ret,ed,loop,adv)
        i=t.index('@DOC@'); h,f=t[:i],t[i:]
        sig=f[f.index('void'):f.index('{')]; body=f[f.index('{\n')+2:]
        if pre==0: yield f'x{ret}{ed}{ct==Q:d}0',t
        elif pre==1: yield f'x{ret}{ed}{ct==Q:d}1',t.replace('\n{\n    if (nDstStride','\n{\n    const unsigned int nVectors = nCount;\n    if (nDstStride').replace('nCount * ','nVectors * ').replace('* nCount','* nVectors').replace('nCount);\n   ','nVectors);\n   ') if 'nCount);' else t
        else:
            ict={2:U,3:Q,4:'const unsigned int&'}[pre]
            if pre==4 and ct==Q: continue
            isig=sig.replace(f'sub_0000000{va}',cname).replace(f'{ct} nCount',f'{ict} nCount')
            yield f'x{ret}{ed}{ct==Q:d}{pre}',h+f"static __forceinline {isig}{{\n{body}\n@DOC@// 0x0000000{va}\n{sig}{{\n    {cname}(pDst, nDstStride, pSrc, nSrcStride, nCount);\n}}\n"
