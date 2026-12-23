import sys,itertools,re; sys.path.insert(0,'/root/s/eq'); import fdf
B=dict(fdf.gen())['cond unsigned int unsigned int set']
B=B.replace('_InterlockedExchangeAdd(&nRefs, -1) == 1','(*(std::atomic<int>*)&nRefs)-- == 1').replace('#include <intrin.h>\n','#include <atomic>\n').replace('#include <emmintrin.h>\n','')
B='// iblis: std:c++17\n'+B
def gen():
  for d in ('def','bind'):
    for arr in ('two','one','rows','static'):
      for scope in ('unsigned int','unsigned long long','int'):
       for w in ('unsigned int','int'):
        s=B.replace('for (unsigned int nCurve','for (%s nCurve'%scope).replace('for (unsigned int nWay','for (%s nWay'%w)
        if d=='bind': 
            s=s.replace('Definition_141083170 tDefinition;','Binding_141083170 tBinding;').replace('tDefinition.tBinding','tBinding')
        if arr=='one':
            s=s.replace('extern void* const g_00000001416D18A0[4];   // 0x00000001416D18A0\nextern void* const g_00000001416D1800[4];   // 0x00000001416D1800\n','extern void* const g_00000001416D1800[6][4];   // 0x00000001416D1800\n').replace('g_00000001416D18A0[nCurve]','g_00000001416D1800[5][nCurve]').replace('g_00000001416D1800[nCurve]','g_00000001416D1800[0][nCurve]')
        if arr=='rows':
            s=s.replace('extern void* const g_00000001416D18A0[4];   // 0x00000001416D18A0\nextern void* const g_00000001416D1800[4];   // 0x00000001416D1800\n','extern void* const g_00000001416D1800[24];   // 0x00000001416D1800\n').replace('g_00000001416D18A0[nCurve]','g_00000001416D1800[nCurve + 20]')
        if arr=='static': s=s.replace('extern void* const','extern void*')
        yield ' '.join((d,arr,scope,w)),s
