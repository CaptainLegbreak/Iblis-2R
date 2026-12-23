from grid3 import *
O0='inline T operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }'
v='1410310C0'; n=0
for src in ('z006','z038'):
  s=open(f'{W}{v}/{src}.cpp').read()
  for x in ('return *(const T*)(pData + nStride * nIndex);','const unsigned int nOffset = nIndex * nStride; return *(const T*)(pData + nOffset);','const unsigned int nOffset = nStride * nIndex; return *(const T*)(pData + nOffset);','return *(const T*)(pData + (unsigned long long)(nStride * nIndex));','return *(const T*)&pData[nStride * nIndex];','const T* p = (const T*)(pData + nStride * nIndex); return *p;','unsigned int nOffset = nStride; nOffset *= nIndex; return *(const T*)(pData + nOffset);'):
    for fx in range(3):
      t=rep(s,O0,'inline T operator[](unsigned int nIndex) const { '+x+' }')
      if fx==1: t=t.replace('_mm_shuffle_ps(_mm_set_ss(_mm_cvtss_f32(vScale)), _mm_set_ss(_mm_cvtss_f32(vScale)), 0)','vScale')
      if fx==2: t=t.replace('_mm_shuffle_ps(_mm_set_ss(_mm_cvtss_f32(vScale)), _mm_set_ss(_mm_cvtss_f32(vScale)), 0)','vFirst')
      w(v,f'p{n:02d}',t); n+=1
v='141030010'; s=open(f'{W}{v}/y048.cpp').read(); A=MASK[1]; n=0
i=s.index('__forceinline __m128 Mask3_14102AF00()'); j=s.index('__forceinline __m128 Mask1_')
L='                        __m128 v = _mm_sub_ps('
G='extern const __m128 g_00000001416CEA80;   // 0x00000001416CEA80\n'
R=[lambda t:rep(t,A,'_mm_and_ps(*pPoint, g_00000001416CEA80)'),lambda t:rep(t,A,'_mm_and_ps(g_00000001416CEA80, *pPoint)'),
 lambda t:rep(rep(t,A,'vPoint'),L,'                        const __m128 vPoint = _mm_and_ps(Mask3_14102AF00(), *pPoint);\n'+L),
 lambda t:rep(rep(t,A,'vPoint'),L,'                        __m128 vPoint = Mask3_14102AF00();\n                        vPoint = _mm_and_ps(vPoint, *pPoint);\n'+L),
 lambda t:rep(rep(t,A,'vPoint'),L,'                        __m128 vPoint = *pPoint;\n                        vPoint = _mm_and_ps(vPoint, Mask3_14102AF00());\n'+L),
 lambda t:rep(t,A,'_mm_and_ps(Mask3_14102AF00(), _mm_loadu_ps((const float*)pPoint))'),
 lambda t:rep(t,A,'And3(*pPoint)').replace('struct CellBound_14102AF00\n','__forceinline __m128 And3(const __m128& v) { return _mm_and_ps(Mask3_14102AF00(), v); }\nstruct CellBound_14102AF00\n',1),
 lambda t:rep(t,A,'And3(*pPoint)').replace('struct CellBound_14102AF00\n','__forceinline __m128 And3(__m128 v) { return _mm_and_ps(Mask3_14102AF00(), v); }\nstruct CellBound_14102AF00\n',1),
 lambda t:rep(t,A,'_mm_andnot_ps(Mask3N(), *pPoint)').replace('struct CellBound_14102AF00\n','__forceinline __m128 Mask3N() { return _mm_xor_ps(Mask3_14102AF00(), _mm_castsi128_ps(_mm_set1_epi32(-1))); }\nstruct CellBound_14102AF00\n',1),
 lambda t:rep(t,'++i, ++pPoint)','++i)').replace(A,'_mm_and_ps(Mask3_14102AF00(), pPoint[i])').replace('((const unsigned int*)pPoint)[3]','((const unsigned int*)&pPoint[i])[3]'),
 lambda t:rep(t,'        const __m128 vFirst = _mm_load_ss(&fScale);','        const __m128 vFirst = _mm_load_ss(&this->fScale);')]
for r in R:
  for cx in (0,1):
    t=r(s)
    if 'g_00000001416CEA80' in t: t=t[:i]+G+t[i:]
    if cx: t=rep(t,'// iblis: fp:fast\n','// iblis: fp:fast\n// iblis: std:c++17\n')
    w(v,f'n{n:02d}',t); n+=1
