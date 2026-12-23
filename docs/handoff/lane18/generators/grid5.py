from grid3 import *
import re
O0='inline T operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }'
OR='inline const T& operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }'
T='                            '
def calls(v):
  VC='Vec_'+v
  full=f'pSink->Add(pSink->pSource->GetStream<{VC}>(nStorage, pSink->tStream)[nElement], vDistance, nPending);'
  G=f'pSink->pSource->GetStream<{VC}>(nStorage, pSink->tStream)'
  V=f'const View_{v}<{VC}> tView = {G};\n{T}'
  return full,{'a':V+'pSink->Add(tView[nElement], vDistance, nPending);','b':V+f'const {VC} tPosition = tView[nElement];\n{T}pSink->Add(tPosition, vDistance, nPending);',
   'd':full,'e':f'const {VC} tPosition = {G}[nElement];\n{T}pSink->Add(tPosition, vDistance, nPending);','h':f'const {VC}& tPosition = {G}[nElement];\n{T}pSink->Add(tPosition, vDistance, nPending);',
   'i':V+f'const {VC}& tPosition = tView[nElement];\n{T}pSink->Add(tPosition, vDistance, nPending);','j':V+f'{VC} tPosition;\n{T}tPosition = tView[nElement];\n{T}pSink->Add(tPosition, vDistance, nPending);'}
v='1410310C0'; full,CC=calls(v); n=0; M={}
Vs={'x':V2,'l':'struct Vector4_1410318D0\n{\n    long long n;\n};\n','u':'union Vector4_1410318D0\n{\n    float a[2];\n    long long n;\n};\n','m':'struct Vector4_1410318D0\n{\n    union { float a[2]; long long n; };\n\n    Vector4_1410318D0() {}\n    Vector4_1410318D0(const Vector4_1410318D0& t) : n(t.n) {}\n    Vector4_1410318D0& operator=(const Vector4_1410318D0& t) { n = t.n; return *this; }\n};\n'}
for (ck,c),ok,cp,rt,od,vk,bv in itertools.product(CC.items(),'vr',(0,1),(0,1),(0,1),Vs,(0,1)):
    a=ADD(cp,(P+N+D,N+P+D)[od],rt)
    if bv: a=a.replace('const VEC& tPosition','VEC tPosition')
    s=rep(mk(v,Vs[vk],a),full,c)
    if ok=='r': s=rep(s,O0,OR)
    nm=f'z{n:03d}'; w(v,nm,s); M[nm]=(ck,ok,cp,rt,od,vk,bv); n+=1
open(f'/home/claude/exp/map_{v}','w').write('\n'.join(f'{a} {b}' for a,b in M.items())); print(n)
v='141030010'; s=open(f'{W}{v}/y048.cpp').read(); A=MASK[1]
for i,x in enumerate(['_mm_and_ps(*pPoint, Mask3_14102AF00())','_mm_and_ps(vMask, *pPoint)','_mm_and_ps(*pPoint, vMask)','_mm_and_ps(Mask3_14102AF00(), _mm_load_ps((const float*)pPoint))','(Float4(Mask3_14102AF00()) & Float4(*pPoint)).m','_mm_and_ps(*reinterpret_cast<const __m128*>(&s_tMask3), *pPoint)','(Float4(*pPoint) & Float4(Mask3_14102AF00())).m']):
    t=rep(s,A,x)
    t=t.replace('__forceinline Float4 LoadFloat4(','__forceinline Float4 operator&(const Float4& a, const Float4& b) { return Float4(_mm_and_ps(a.m, b.m)); }\n__forceinline Float4 LoadFloat4(',1)
    if 'vMask' in x: t=rep(t,'                        __m128 v = _mm_sub_ps','                        const __m128 vMask = Mask3_14102AF00();\n                        __m128 v = _mm_sub_ps')
    if 's_tMask3' in x: t=rep(t,'struct CellBound_14102AF00\n','extern "C" const __declspec(align(16)) unsigned int s_tMask3[4] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0 };\nstruct CellBound_14102AF00\n')
    w(v,f'm{i}',t)
