V='1407E4430'
def gen():
    B='    Index_%s tIndex = { (int)nIndex };\n    return tIndex;\n'%V
    for f in 'gf':
        S=open('/tmp/b44%s.cpp'%f).read()
        t=S.replace(B,'    pIndex->nIndex = (int)nIndex;\n    return pIndex;\n').replace('sub_0000000%s(const Entry'%V,'sub_0000000%s(Index_%s* pIndex, const Entry'%(V,V)).replace('Index_%s Table_%s::'%(V,V),'Index_%s* Table_%s::'%(V,V)).replace('    Index_%s sub_'%V,'    Index_%s* sub_'%V)
        yield f,t
        yield f+'7','// iblis: std:c++17\n'+t
