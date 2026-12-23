from grid3 import *
v='1410310C0'; n=0
O0='inline T operator[](unsigned int nIndex) const { return *(const T*)(pData + nIndex * nStride); }'
OL='inline T operator[](unsigned int nIndex) const { const unsigned int nOffset = nIndex * nStride; return *(const T*)(pData + nOffset); }'
OZ='inline T operator[](unsigned int nIndex) const { return *(const T*)(pData + (unsigned long long)nIndex * nStride); }'
PR=lambda t:t.replace('++i, ++pPoint)','++i)').replace('(const float*)pPoint)','(const float*)&pPoint[i])').replace('((const unsigned int*)pPoint)[3]','((const unsigned int*)&pPoint[i])[3]')
VI='const View_'+v+'<Vec_'+v+'> tView'
for src in ('z006','z022'):
  s=open(f'{W}{v}/{src}.cpp').read()
  dl='                            const unsigned int nElement = t.nElement;\n                            const unsigned int nStorage = t.nStorage;\n'
  assert dl in s and VI in s
  E=[lambda t:t,PR,lambda t:rep(t,'for (unsigned int i = 0; i < nPoints; ++i, ++pPoint)','for (unsigned int i = nPoints; i != 0; --i, ++pPoint)'),
     lambda t:rep(t,'const Cell_14102AF00& tCell','const Cell_14102AF00 tCell')]
  F=[lambda t:t,lambda t:rep(t,dl,'').replace('(nStorage, ','(t.nStorage, ').replace('[nElement]','[t.nElement]'),
     lambda t:rep(t,dl,'\n'.join(dl.strip('\n').split('\n')[::-1])+'\n'),
     lambda t:rep(t,dl,dl.split('\n')[1]+'\n').replace('[nElement]','[t.nElement]'),
     lambda t:rep(t,'unsigned int GetElement() const { return nPacked & 0xFFFF; }','unsigned int GetElement() const { return (unsigned short)nPacked; }')]
  for e,f,o in itertools.product(E,F,(O0,OL,OZ)):
      w(v,f'q{n:03d}',rep(f(e(s)),O0,o)); n+=1
print(n)
