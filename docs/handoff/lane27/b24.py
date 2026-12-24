W='/home/claude/iblis-2r/work/'
import os,re
Q='/home/claude/iblis-2r/queue/matched/'
def rd(v): return open(Q+v+'/candidate.cpp').read()
def out(v,s,n='a'):
    os.makedirs(W+v,exist_ok=True); open(W+v+'/%s.cpp'%n,'w').write(s)
def tw(a,b,*q):
    s=rd(a).replace(a,b)
    for x,y in q:
        assert x in s,(b,x[:60]); s=s.replace(x,y)
    return s
out('1409C3C10',tw('1409C3C80','1409C3C10'))
out('14079AF10',tw('14079AF90','14079AF10',('0000000140783630','0000000140783790'),('int* pValue','float* pValue'),('int nCode; ','float fValue;'),('pResult->nCode = 0','pResult->fValue = 0'),('(int*)pResult','&pResult->fValue')))
out('14103E170',tw('14103C7D0','14103E170',('nCount * 8','nCount * 16'),('8-byte pixels','16-byte pixels'),
 ('''// Maps pixels through a 256-entry table: the first three bytes of each 4-byte pixel go through the table, the fourth
// (alpha) is copied as is.
// Converts pixels; the calls also pass where each side starts, which it does not read.
''','// Converts pixels; the calls also pass where each side starts, which it does not read.\n'),
 ('void sub_0000000140FF95F0(const unsigned char* pSrc, const unsigned char* pSrcStart, unsigned char* pDst, unsigned char* pDstStart, unsigned int nSize);   // 0x0000000140FF95F0','void sub_0000000140FF9100(const char* pSource, void* pUnused, char* pDest, void* pUnused2, int nCount);   // 0x0000000140FF9100'),
 ('sub_0000000140FF95F0(tSource.pBlock->pPayload, tSource.pBlock->pPayload, tOut.pBlock->pPayload, tOut.pBlock->pPayload, nCount * 4)','sub_0000000140FF9100((const char*)tSource.pBlock->pPayload, tSource.pBlock->pPayload, (char*)tOut.pBlock->pPayload, tOut.pBlock->pPayload, nCount * 4)')))
for v in ('1412C7330','1412A57C0'):
    s=tw('140A9F060',v)
    out(v,s.replace('unsigned int nFlags) noexcept\n','unsigned int nFlags)\n'))
    out(v,s.replace('unsigned int nFlags) noexcept\n','unsigned int nFlags)\n').replace('__std_exception_data* pData) noexcept;','__std_exception_data* pData);'),'b')
    c=s[:s.index('struct __std_exception_data')].replace('// Scalar deleting destructor: an exception object of the C++ runtime.\n','').replace('extern "C" void _ReadWriteBarrier();\n#pragma intrinsic(_ReadWriteBarrier)\n','').replace('        _ReadWriteBarrier();   // non-original: keeps the two stores in this order\n','')+'''struct __std_exception_data
{
    const char* pWhat;
    bool bDoFree;
};
extern "C" void __std_exception_destroy(__std_exception_data* pData) noexcept;   // 0x00000001414E2914
extern void* g_0000000141557A80[];   // 0x0000000141557A80

// An exception object of the C++ runtime.
struct Exception_VVV
{
    const void* pVtbl;                      // 0x00
    __std_exception_data tData;             // 0x08

    __forceinline ~Exception_VVV()
    {
        pVtbl = g_0000000141557A80;
        __std_exception_destroy(&tData);
    }
    Exception_VVV* sub_0000000VVV(unsigned int nFlags);
};

// Scalar deleting destructor.
// 0x0000000VVV
Exception_VVV* Exception_VVV::sub_0000000VVV(unsigned int nFlags)
{
    this->~Exception_VVV();
    if (nFlags & 1)
        GetAllocator()->Free(this);
    return this;
}
'''.replace('VVV',v)
    out(v,c,'c')
    out(v,c.replace('// iblis: eh:sc\n',''),'d')
    out(v,c.replace('(nFlags & 1)\n        GetAllocator()->Free(this);','(nFlags & 1)\n    {\n        IAllocator* const pAllocator = GetAllocator();\n        pAllocator->Free(this);\n    }'),'e')
out('140819FA0',tw('1407C44B0','140819FA0',('std::tuple<const Sparse_1404C61B0*, const Sparse_1404C61B0*, const Sparse_1404C61B0*>','std::tuple<const Sparse_1404C61B0*>'),(' || std::get<1>(tFilter)->contains(nEntity) || std::get<2>(tFilter)->contains(nEntity)',''),('is in every unchecked storage and in none of the three\n// excluded ones (std::tuple keeps them in reverse order, so the last field is tested first).','is in every unchecked storage and not in the\n// excluded one.')))
s=tw('1405D8500','14068CCE0',('extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);\n#pragma intrinsic(_InterlockedExchangeAdd)\n','#include <vector>\n'),
('''    Ref_1405D8500(const Ref_1405D8500& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
'''.replace('1405D8500','14068CCE0'),'''    Ref_14068CCE0(Ref_14068CCE0&& other) : pShared(other.pShared) { other.pShared = nullptr; }
'''),('    Record_14068CCE0(const Record_14068CCE0& other);\n','    Record_14068CCE0(Record_14068CCE0&& other) = default;\n'))
s=s[:s.index('// Copy constructor')]+'''struct List_14068CCE0
{
    Record_14068CCE0* pFirst;               // 0x00
    Record_14068CCE0* pLast;                // 0x08
    Record_14068CCE0* pEnd;                 // 0x10

    Record_14068CCE0* sub_000000014068F160(Record_14068CCE0* pWhere, Record_14068CCE0&& tRecord);   // 0x000000014068F160
    void Add(Record_14068CCE0&& tRecord);
};

// Adds a record at the end, growing the list when it is full.
// 0x000000014068CCE0
void List_14068CCE0::Add(Record_14068CCE0&& tRecord)
{
    if (pLast != pEnd)
    {
        new (pLast) Record_14068CCE0(static_cast<Record_14068CCE0&&>(tRecord));
        ++pLast;
        return;
    }
    sub_000000014068F160(pLast, static_cast<Record_14068CCE0&&>(tRecord));
}
'''
out('14068CCE0',s.replace('#include <vector>','#include <new>'))
def deq(v,elt,body,desc):
    s=tw('1405EB440',v)
    s=s[s.index('struct IAllocator_415AEB00'):]
    i=s.index('struct Entry_'+v); j=s.index('struct Deque_'+v+';')
    s=s[:i]+elt+'\n'+s[j:]
    i=s.index('            if (tEntry.nCapacity >= 0)'); j=s.index('            itCurrent = ++it;')
    s=s[:i]+body+s[j:]
    return s.replace('// 0x0000000%s\nvoid Deque'%v,'// %s\n// 0x0000000%s\nvoid Deque'%(desc,v))
out('140C722F0',deq('140C722F0','''struct Object_140C722F0
{
    virtual void Destroy(int nFlags);
};
struct Entry_140C722F0
{
    Object_140C722F0* pObject;              // 0x00
};
''','            if (tEntry.pObject)\n                tEntry.pObject->Destroy(1);\n','Deletes every object of a deque of pointers (8 per block), then frees the blocks and the block map.'))
out('1407B0610',deq('1407B0610','''extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_1407B0610
{
    virtual void Destroy(int nFlags);
    long nRefCount;                         // 0x08
};
struct Entry_1407B0610
{
    Object_1407B0610* pObject;              // 0x00
};
''','            if (tEntry.pObject && _InterlockedExchangeAdd(&tEntry.pObject->nRefCount, -1) == 1)\n                tEntry.pObject->Destroy(1);\n','Drops a deque\'s references to its objects (8 per block), then frees the blocks and the block map.'))
for v,fl,ty,nm in (('14090AEB0','0x200' ,'int','Int'),('14090AEB0','0x400','unsigned int','Uint')):
    mask={'14090AEB0':'0x20','14090AEB0':'0x40'}[v]
    s=tw('14090AD50',v,('    bool GetBool() const { return Flags() == 0xA; }          // kTrueFlag','    bool Is%s() const { return (Flags() & %s) != 0; }          // k%sFlag\n    %s Get%s() const { return data.n%s; }'%(nm,mask,nm,ty,nm,nm)),
     ('inline bool Get_','inline %s Get_'%ty),('    if (tFound != MemberEnd_%s(pObject))\n        return tFound->value.GetBool();\n    return false;'%v,'    if (tFound != MemberEnd_%s(pObject) && tFound->value.Is%s())\n        return tFound->value.Get%s();\n    return 0;'%(v,nm,nm)),
     ('    bool value;  ','    %s value;  '%ty),('bool value_','%s value_'%ty),('const bool& value','const %s& value'%ty),('    bool value = Get_','    %s value = Get_'%ty))
    out(v,s)
    s2=s.replace('    virtual void Slot0();   // 0x0000000140909DB0\n    virtual void Slot1();   // 0x000000014090BAB0\n','    const void* pVtbl;                      // 0x00\n').replace(': sName(szName) {}',': pVtbl(g_0000000141672310), sName(szName) {}').replace('Parameter_%s(szName), value(value_) {}'%v,'Parameter_%s(szName), value(value_) { pVtbl = g_0000000141672310; }'%v).replace('// A named parameter.','extern const char g_0000000141672310[];   // 0x0000000141672310\n// A named parameter.')
    out(v,s2,'b')
s=tw('1401F4B70','1401F4F40',('struct Node{uintptr_t uninitialized;Link','struct Node{Link'))
out('1401F4F40',s); out('1401F4F40',s.replace('volatile int offset','int offset').replace('// non-original: volatile offset view retains the two observed offset snapshots around link mutation.\n',''),'b')
s=tw('1408A16B0','1408A1840')
i=s.index('// The value: an empty'); j=s.index('struct Node_')
s=s[:i]+'''// The value: an empty record.
struct Value_1408A1840
{
    U64 n00 = 0;                            // 0x00
    int n08;                                // 0x08
    bool b0C = false;                       // 0x0C
    bool b0D = false;                       // 0x0D
    int n10 = 0;                            // 0x10
    U64 n18 = 0;                            // 0x18
    U64 n20 = 0;                            // 0x20
};
'''+s[j:]
s=s.replace('InnerTable_','Value_').replace('0x30,16','0x38,16').replace('holding an empty table (8 buckets, load factor 1)','holding an empty record').replace('from an int to a hash table','from an int to a record')
out('1408A1840',s); out('1408A1840',s.replace('    bool b0C = false;                       // 0x0C\n    bool b0D = false;                       // 0x0D\n','    short n0C = 0;                          // 0x0C\n'),'b')
