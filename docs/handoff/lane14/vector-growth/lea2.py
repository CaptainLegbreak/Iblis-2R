import sys,re,subprocess,os
v='1405B6090'; g={}; exec(open('/home/claude/s/en_%s.py'%v).read(),g); T=dict(zip(g['LAB'],g['TEXTS'])); b=T['0 0 0 0 0 0 0 1 0 1 nnn']
R=lambda *p: __import__('functools').reduce(lambda t,x: t.replace(*x) if x[0] in t else print('MISSING',x[0][:60]) or t,p,b)
dc='    Record_1405BB4A0(const Record_1405BB4A0&) = default;\n'
V={'base':b,
'explicit ctor':R((dc,'    Record_1405BB4A0(const Record_1405BB4A0& t) : tHandle(t.tHandle), tItems(t.tItems) {}\n')),
'plain handle':R((dc,'    Record_1405BB4A0(const Record_1405BB4A0& t) : tItems(t.tItems) { tHandle.nId = t.tHandle.nId; }\n'),('    Handle(const Handle& t)','    Handle() {}\n    Handle(const Handle& t)')),
'no handle':R((dc,'    Record_1405BB4A0(const Record_1405BB4A0& t) : tItems(t.tItems) {}\n'),('    Handle(const Handle& t)','    Handle() {}\n    Handle(const Handle& t)')),
'param ref const&':R(('InPlaceArray(const InPlaceArray& tOther)\n','InPlaceArray(const InPlaceArray& tOther_)\n'),('        nSize = 0; pData','        const InPlaceArray* const& pO = &tOther_; const InPlaceArray& tOther = *pO;\n        nSize = 0; pData')),
'size first':R(('        const T* pLast = tOther.pData + tOther.nSize;','        const unsigned long long nN = tOther.nSize;\n        const T* pLast = tOther.pData + nN;')),
'int bits':R(('unsigned long long nSize;   ','long long nSize;   ')),
'no dtor':R(('    ~InPlaceArray()','    void Drop_()')),
'item copy':R(('struct Item { void* pValue; CountedRef tOwner; };','struct Item { void* pValue; CountedRef tOwner; Item(const Item& t) : pValue(t.pValue), tOwner(t.tOwner) {} };')),
}
for k,t in V.items():
    open('/home/claude/iblis-2r/work/%s/candidate.cpp'%v,'w').write(t); s=subprocess.run(['mm',v],capture_output=True,text=True).stdout.split('\n')
    o=subprocess.run(['fa',v,'_Emplace_reallocate',r'lea r\w+, \[r\w+ \+ r\w+\]'],capture_output=True,text=True).stdout
    print(k,'|',s[1][:60],'|',s[2][:90],'|',o.split('\n',1)[-1].replace('\n',' ')[:200])
