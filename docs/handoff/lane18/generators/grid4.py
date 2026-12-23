from grid3 import *
import glob,os
OPS={'v':None,'r':'inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }',
'p':'inline const T* At(unsigned int nIndex) const { return (const T*)(pData + nIndex * nStride); }'}
O0='inline T operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }'
for v in OB:
  VC='Vec_'+v; n=0
  full=f'pSink->Add(pSink->pSource->GetStream<{VC}>(nStorage, pSink->tStream)[nElement], vDistance, nPending);'
  dl='                            const unsigned int nElement = t.nElement;\n                            const unsigned int nStorage = t.nStorage;\n'
  T='                            '
  calls={'a':f'const View_{v}<{VC}> tView = pSink->pSource->GetStream<{VC}>(nStorage, pSink->tStream);\n{T}pSink->Add(tView[nElement], vDistance, nPending);',
   'b':f'const View_{v}<{VC}> tView = pSink->pSource->GetStream<{VC}>(nStorage, pSink->tStream);\n{T}const {VC} tPosition = tView[nElement];\n{T}pSink->Add(tPosition, vDistance, nPending);',
   'c':f'const View_{v}<{VC}>& tView = pSink->pSource->GetStream<{VC}>(nStorage, pSink->tStream);\n{T}pSink->Add(tView[nElement], vDistance, nPending);',
   'd':full,
   'e':f'const Storages_{v}* pSource = pSink->pSource;\n{T}const View_{v}<{VC}> tView = pSource->GetStream<{VC}>(nStorage, pSink->tStream);\n{T}pSink->Add(tView[nElement], vDistance, nPending);',
   'f':f'const Index_{v} tStream = pSink->tStream;\n{T}const View_{v}<{VC}> tView = pSink->pSource->GetStream<{VC}>(nStorage, tStream);\n{T}pSink->Add(tView[nElement], vDistance, nPending);',
   'g':f'const Index_{v}& tStream = pSink->tStream;\n{T}pSink->Add(pSink->pSource->GetStream<{VC}>(nStorage, tStream)[nElement], vDistance, nPending);'}
  M={}
  for (ck,c),ok,cp,rt,od,sg,vk in itertools.product(calls.items(),'vr',(0,1),(0,1),(0,1),(0,1),'xa'):
      s=mk(v,V2 if vk=='x' else V2.replace('    float x;\n    float y;\n','    float a[2];\n'),ADD(cp,(P+N+D,N+P+D)[od],rt))
      s=rep(s,full,c)
      if OPS[ok]: s=rep(s,O0,OPS[ok])
      if sg: s=rep(s,dl,'').replace('(nStorage, ','(t.nStorage, ').replace('[nElement]','[t.nElement]')
      nm=f'y{n:03d}'; w(v,nm,s); M[nm]=(ck,ok,cp,rt,od,sg,vk); n+=1
  open(f'/home/claude/exp/map_{v}','w').write('\n'.join(f'{a} {b}' for a,b in M.items()))
