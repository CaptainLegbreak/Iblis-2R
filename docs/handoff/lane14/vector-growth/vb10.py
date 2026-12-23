exec(open('/home/claude/s/vb9.py').read().split("if __name__=='__main__':\n    C=Fn")[0])
A=set(sys.argv[1:])
e('1406FE9D0','Object_1406FE9D0',opaque('Object_1406FE9D0',0x110,copy='1406FC850',move='1401B01C0',dtor='1401B0260'),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline')
e('1406FEBD0','Object_1406FEBD0',opaque('Object_1406FEBD0',0x80,copy='1406FC7C0',move='1401B03A0',dtor='1401B0410'),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline')
e('140835410','Value','''struct Value
{
    @0@
    @1@
};
''',[['float a[45];','int a[45];'],['','Value() {} Value(const Value&) = default;']],Ps=['nnn'],arg='c',eb=1,umove=('140839A40',3),copyr='move',change='inline')
e('1408382E0','SharedRef',REFS.replace('    ~SharedRef();\n','    ~SharedRef();\n'),[['']],Ps=['nnn'],arg='m',umove='inline',copyr='loop',change='inline',drange='140548190')
M=Fn('14024D5D0')
FF=forms(['            Copy(pFirst, pLast, pTo);\n','            for (; pFirst != pLast; ++pFirst, ++pTo)\n                *pTo = *pFirst;\n'])
DD=[['InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()'],['']]
e('14070F890','Record_140710380',M.decl()+arr('',M.call('this','&tOther'))+'''struct Record_140710380
{
    InPlaceArray<int, 4> tItems;   // 0x00
    Record_140710380(const Record_140710380&) = default;
    Record_140710380(Record_140710380&&) = default;
    ~Record_140710380();
};
''',[NO]*7+[FF]+DD,Ps=['nnn'],arg='m',umove='140710380',copyr='loop',change='inline',drange='140597360')
M=Fn('14057EA60'); D5=Fn('1405A3410')
e('140838650','SmallArray_140839220',REFS.replace('    ~CountedRef();\n','')+M.decl()+D5.decl()+arr('',M.call('this','&tOther'))+'''struct SmallArray_140839220
{
    InPlaceArray<CountedRef, 3> tItems;   // 0x00
    SmallArray_140839220(const SmallArray_140839220&) = default;
    SmallArray_140839220(SmallArray_140839220&&) = default;
    ~SmallArray_140839220() { %s; }
};
'''%D5.call('this'),[NO]*7+[forms(LP[:2])]+[['InPlaceArray(const InPlaceArray& tOther)','InPlaceArray(const InPlaceArray& tOther) : InPlaceArray()'],['','nSize = 0; pData = reinterpret_cast<T*>(aBuffer); nCapacity = N; bInPlace = 1;']],Ps=['nnn'],arg='m',umove='140839220',copyr='loop',change='inline')
