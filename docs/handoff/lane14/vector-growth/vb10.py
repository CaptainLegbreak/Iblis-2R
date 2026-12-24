exec(open('/home/claude/s/vb9.py').read().split("if __name__=='__main__':\n    C=Fn")[0])
A=set(sys.argv[1:])
e('14068EDA0','Object_14068EDA0',opaque('Object_14068EDA0',0x110,copy='14068CC20',move='140172870',dtor='140172910'),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline')
e('14068EFA0','Object_14068EFA0',opaque('Object_14068EFA0',0x80,copy='14068CB90',move='140172A50',dtor='140172AC0'),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline')
e('1407C4250','Value','''struct Value
{
    @0@
    @1@
};
''',[['float a[45];','int a[45];'],['','Value() {} Value(const Value&) = default;']],Ps=['nnn'],arg='c',eb=1,umove=('1407C8880',3),copyr='move',change='inline')
e('1407C7120','SharedRef',REFS.replace('    ~SharedRef();\n','    ~SharedRef();\n'),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline',drange='1404D9940')
M=Fn('140208280')
FF=forms(['            Copy(pFirst, pLast, pTo);\n','            for (; pFirst != pLast; ++pFirst, ++pTo)\n                *pTo = *pFirst;\n'])
DD=[['InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()'],['']]
e('14069FB90','Record_1406A0680',M.decl()+arr('',M.call('this','&tOther'))+'''struct Record_1406A0680
{
    InPlaceArray<int, 4> tItems;   // 0x00
    Record_1406A0680(const Record_1406A0680&) = default;
    Record_1406A0680(Record_1406A0680&&) = default;
    ~Record_1406A0680();
};
''',[NO]*7+[FF]+DD,Ps=['nnn'],arg='m',umove='1406A0680',copyr='loop',change='inline',drange='140528A30')
M=Fn('140510050'); D5=Fn('140534AE0')
e('1407C7490','SmallArray_1407C8060',REFS.replace('    ~CountedRef();\n','')+M.decl()+D5.decl()+arr('',M.call('this','&tOther'))+'''struct SmallArray_1407C8060
{
    InPlaceArray<CountedRef, 3> tItems;   // 0x00
    SmallArray_1407C8060(const SmallArray_1407C8060&) = default;
    SmallArray_1407C8060(SmallArray_1407C8060&&) = default;
    ~SmallArray_1407C8060() { %s; }
};
'''%D5.call('this'),[NO]*7+[forms(LP[:2])]+[['InPlaceArray(const InPlaceArray& tOther)','InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()'],['','nSize = 0; pData = reinterpret_cast<T*>(aBuffer); nCapacity = N; bInPlace = 1;']],Ps=['nnn'],arg='m',umove='1407C8060',copyr='loop',change='inline')
