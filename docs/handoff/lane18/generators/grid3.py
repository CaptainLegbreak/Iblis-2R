from grid import *
call='pSink->Add(pSink->pSource->GetStream<Vector4_1410318D0>(nStorage, pSink->tStream)[nElement], vDistance, nPending);'
OB={'1410310C0':('Object_1410322D0','141032F50','1410322D0'),'141030010':('Object_141032520','1410335F0','141032520')}
MASK=('_mm_and_ps(_mm_loadu_ps((const float*)pPoint), Mask3_14102AF00())','_mm_and_ps(Mask3_14102AF00(), *pPoint)')
def mk(v,vec,add,edit=None):
    o,f,d=OB[v]; s=base(v,o,vec,add.replace('VEC','Vec_'+v),f,d)
    if v=='141030010': s=rep(s,*MASK)
    return s
if __name__=='__main__':
  for v in OB:
    n=0
    for cp,rt,od in itertools.product((0,1),(0,1),(P+N+D,N+P+D)):
      for e in range(7):
        s=mk(v,V2,ADD(cp,od,rt)); VC='Vec_'+v
        dl='                            const unsigned int nElement = t.nElement;\n                            const unsigned int nStorage = t.nStorage;\n'
        if e==1: s=rep(rep(s,dl,''),'(nStorage, pSink->tStream)[nElement]','(t.nStorage, pSink->tStream)[t.nElement]')
        if e==2: s=rep(s,'GetStream(int nStorage','GetStream(unsigned int nStorage')
        if e==3: s=rep(s,f'inline View_{v}(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s) {{}}',f'inline View_{v}(const void* p, unsigned int c, unsigned int s) : pData((const char*)p), nStride(s), nCount(c) {{}}'); s=rep(s,'    unsigned int nStride;\n\n    inline View','    unsigned int nStride;\n    unsigned int nCount;\n\n    inline View'); s=rep(s,'pData(nullptr), nStride(0) {}','pData(nullptr), nStride(0), nCount(0) {}')
        if e==4: s=rep(s,f'pSink->Add(pSink->pSource->GetStream<{VC}>(nStorage, pSink->tStream)[nElement], vDistance, nPending);',f'const View_{v}<{VC}> tView = pSink->pSource->GetStream<{VC}>(nStorage, pSink->tStream);\n                            pSink->Add(tView[nElement], vDistance, nPending);')
        if e==5: s=rep(s,'    template<class T>\n    inline View','    template<class T>\n    __forceinline View')
        if e==6: s=rep(s,'inline T operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }','inline T operator[](unsigned int nIndex) const { const T* p = (const T*)(pData + nIndex * nStride); T t = *p; return t; }')
        w(v,f'x{e}{n:02d}',s)
      n+=1
