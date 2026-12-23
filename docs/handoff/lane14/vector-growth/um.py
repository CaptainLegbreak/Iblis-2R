# um.py VA: forms of the move loop in _Umove for a candidate whose _Umove is 'inline'
import sys,subprocess,re,itertools
v=sys.argv[1]; b=open(sys.argv[2] if len(sys.argv)>2 else f'/home/claude/iblis-2r/work/{v}/candidate.cpp').read()
m=re.search(r'(template<> __forceinline (\w+)\* std::vector<\w+>::_Umove\(\w+\* pFirst, \w+\* pLast, \w+\* pTo\) )\{ return std::_Uninitialized_move\(pFirst, pLast, pTo, _Getal\(\)\); \}\n',b); E=m[2]
BO=f'    std::_Uninitialized_backout_al<std::allocator<{E}>> tBackout{{pTo, _Getal()}};\n'
R='    return tBackout._Release();\n'
F={'bo':BO+'    for (; pFirst != pLast; ++pFirst)\n        tBackout._Emplace_back(std::move(*pFirst));\n'+R,
'cr':BO+f'    {E}* const& p = pFirst;\n    for (; p != pLast; ++pFirst)\n        tBackout._Emplace_back(std::move(*p));\n'+R,
'crl':BO+f'    {E}* const& pEnd = pLast;\n    for (; pFirst != pEnd; ++pFirst)\n        tBackout._Emplace_back(std::move(*pFirst));\n'+R,
'post':BO+'    while (pFirst != pLast)\n        tBackout._Emplace_back(std::move(*pFirst++));\n'+R,
'own':BO+f'    for ({E}* p = pFirst; p != pLast; ++p)\n        tBackout._Emplace_back(std::move(*p));\n'+R,
'd':f'    for (; pFirst != pLast; ++pFirst, ++pTo)\n        ::new (static_cast<void*>(pTo)) {E}(std::move(*pFirst));\n    return pTo;\n',
'dp':f'    while (pFirst != pLast)\n        ::new (static_cast<void*>(pTo++)) {E}(std::move(*pFirst++));\n    return pTo;\n',
'dc':f'    {E}* const& p = pFirst;\n    for (; p != pLast; ++pFirst, ++pTo)\n        ::new (static_cast<void*>(pTo)) {E}(std::move(*p));\n    return pTo;\n',
'dt':f'    {E}* const& p = pTo;\n    for (; pFirst != pLast; ++pFirst, ++pTo)\n        ::new (static_cast<void*>(p)) {E}(std::move(*pFirst));\n    return pTo;\n',
'dtc':f'    {E}* const& p = pTo;\n    {E}* const& f = pFirst;\n    for (; f != pLast; ++pFirst, ++pTo)\n        ::new (static_cast<void*>(p)) {E}(std::move(*f));\n    return pTo;\n',
'btc':f'    {E}* const& p = pTo;\n'+BO.replace('{pTo','{p')+'    for (; pFirst != pLast; ++pFirst)\n        tBackout._Emplace_back(std::move(*pFirst));\n'+R,
'lib2':f'    {E}* const& f = pFirst;\n    {E}* const& l = pLast;\n    {E}* const& d = pTo;\n    return std::_Uninitialized_move(f, l, d, _Getal());\n',
'libu':f'    return std::_Uninitialized_move(pFirst, pLast, pTo, _Getal());\n',
}
L=[];X=[]
G=re.search(r'_Umove\(([^;]*)\);\n\s*_Umove\(([^;]*)\);',b)
for k,f in F.items(): L.append(k); X.append(b.replace(m[0],m[1]+'\n{\n'+f+'}\n'))
# the second loop's destination held by a const reference in the growth body
for k in list(F):
    t=X[L.index(k)]
    w=re.search(r'\n( *)_Umove\((\w+), (_?\w+), ([^,;]*pElement[^,;]*|[^,;]*\+ 1[^,;]*)\);',t)
    if w: 
        s=f'\n{w[1]}{{\n{w[1]}    {E}* const& pRest = {w[4]};\n{w[1]}    _Umove({w[2]}, {w[3]}, pRest);\n{w[1]}}}'; L.append(k+' rest'); X.append(t.replace(w[0],s))
open(f'/home/claude/s/en_{v}.py','w').write('LAB=%r\nTEXTS=%r\n'%(L,X)); print(len(L))
print(subprocess.run(['qz',v,f'/home/claude/s/en_{v}.py','4'],capture_output=True,text=True).stdout[:900])
