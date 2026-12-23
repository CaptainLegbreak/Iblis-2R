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
out('140A36900',tw('140A36970','140A36900'))
out('14080C030',tw('14080C0B0','14080C030',('00000001407F4750','00000001407F48B0'),('int* pValue','float* pValue'),('int nCode; ','float fValue;'),('pResult->nCode = 0','pResult->fValue = 0'),('(int*)pResult','&pResult->fValue')))
out('1410C2440',tw('1410C0AA0','1410C2440',('nCount * 8','nCount * 16'),('8-byte pixels','16-byte pixels'),
 ('''// Maps pixels through a 256-entry table: the first three bytes of each 4-byte pixel go through the table, the fourth
// (alpha) is copied as is.
// Converts pixels; the calls also pass where each side starts, which it does not read.
''','// Converts pixels; the calls also pass where each side starts, which it does not read.\n'),
 ('void sub_000000014107D8C0(const unsigned char* pSrc, const unsigned char* pSrcStart, unsigned char* pDst, unsigned char* pDstStart, unsigned int nSize);   // 0x000000014107D8C0','void sub_000000014107D3D0(const char* pSource, void* pUnused, char* pDest, void* pUnused2, int nCount);   // 0x000000014107D3D0'),
 ('sub_000000014107D8C0(tSource.pBlock->pPayload, tSource.pBlock->pPayload, tOut.pBlock->pPayload, tOut.pBlock->pPayload, nCount * 4)','sub_000000014107D3D0((const char*)tSource.pBlock->pPayload, tSource.pBlock->pPayload, (char*)tOut.pBlock->pPayload, tOut.pBlock->pPayload, nCount * 4)')))
for v in ('1413529D0','14132BD70'):
    s=tw('140B18DF0',v)
    out(v,s.replace('unsigned int nFlags) noexcept\n','unsigned int nFlags)\n'))
    out(v,s.replace('unsigned int nFlags) noexcept\n','unsigned int nFlags)\n').replace('__std_exception_data* pData) noexcept;','__std_exception_data* pData);'),'b')
    c=s[:s.index('struct __std_exception_data')].replace('// Scalar deleting destructor: an exception object of the C++ runtime.\n','').replace('extern "C" void _ReadWriteBarrier();\n#pragma intrinsic(_ReadWriteBarrier)\n','').replace('        _ReadWriteBarrier();   // non-original: keeps the two stores in this order\n','')+'''struct __std_exception_data
{
    const char* pWhat;
    bool bDoFree;
};
extern "C" void __std_exception_destroy(__std_exception_data* pData) noexcept;   // 0x0000000141570F54
extern void* g_00000001415E5A80[];   // 0x00000001415E5A80

// An exception object of the C++ runtime.
struct Exception_VVV
{
    const void* pVtbl;                      // 0x00
    __std_exception_data tData;             // 0x08

    __forceinline ~Exception_VVV()
    {
        pVtbl = g_00000001415E5A80;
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
out('14088B3A0',tw('140835670','14088B3A0',('std::tuple<const Sparse_140534A50*, const Sparse_140534A50*, const Sparse_140534A50*>','std::tuple<const Sparse_140534A50*>'),(' || std::get<1>(tFilter)->contains(nEntity) || std::get<2>(tFilter)->contains(nEntity)',''),('is in every unchecked storage and in none of the three\n// excluded ones (std::tuple keeps them in reverse order, so the last field is tested first).','is in every unchecked storage and not in the\n// excluded one.')))
s=tw('140647EB0','1406FC910',('extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);\n#pragma intrinsic(_InterlockedExchangeAdd)\n','#include <vector>\n'),
('''    Ref_140647EB0(const Ref_140647EB0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
'''.replace('140647EB0','1406FC910'),'''    Ref_1406FC910(Ref_1406FC910&& other) : pShared(other.pShared) { other.pShared = nullptr; }
'''),('    Record_1406FC910(const Record_1406FC910& other);\n','    Record_1406FC910(Record_1406FC910&& other) = default;\n'))
s=s[:s.index('// Copy constructor')]+'''struct List_1406FC910
{
    Record_1406FC910* pFirst;               // 0x00
    Record_1406FC910* pLast;                // 0x08
    Record_1406FC910* pEnd;                 // 0x10

    Record_1406FC910* sub_00000001406FED90(Record_1406FC910* pWhere, Record_1406FC910&& tRecord);   // 0x00000001406FED90
    void Add(Record_1406FC910&& tRecord);
};

// Adds a record at the end, growing the list when it is full.
// 0x00000001406FC910
void List_1406FC910::Add(Record_1406FC910&& tRecord)
{
    if (pLast != pEnd)
    {
        new (pLast) Record_1406FC910(static_cast<Record_1406FC910&&>(tRecord));
        ++pLast;
        return;
    }
    sub_00000001406FED90(pLast, static_cast<Record_1406FC910&&>(tRecord));
}
'''
out('1406FC910',s.replace('#include <vector>','#include <new>'))
def deq(v,elt,body,desc):
    s=tw('14065AD90',v)
    s=s[s.index('struct IAllocator_415AEB00'):]
    i=s.index('struct Entry_'+v); j=s.index('struct Deque_'+v+';')
    s=s[:i]+elt+'\n'+s[j:]
    i=s.index('            if (tEntry.nCapacity >= 0)'); j=s.index('            itCurrent = ++it;')
    s=s[:i]+body+s[j:]
    return s.replace('// 0x0000000%s\nvoid Deque'%v,'// %s\n// 0x0000000%s\nvoid Deque'%(desc,v))
out('140CF2C50',deq('140CF2C50','''struct Object_140CF2C50
{
    virtual void Destroy(int nFlags);
};
struct Entry_140CF2C50
{
    Object_140CF2C50* pObject;              // 0x00
};
''','            if (tEntry.pObject)\n                tEntry.pObject->Destroy(1);\n','Deletes every object of a deque of pointers (8 per block), then frees the blocks and the block map.'))
out('140821730',deq('140821730','''extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Object_140821730
{
    virtual void Destroy(int nFlags);
    long nRefCount;                         // 0x08
};
struct Entry_140821730
{
    Object_140821730* pObject;              // 0x00
};
''','            if (tEntry.pObject && _InterlockedExchangeAdd(&tEntry.pObject->nRefCount, -1) == 1)\n                tEntry.pObject->Destroy(1);\n','Drops a deque\'s references to its objects (8 per block), then frees the blocks and the block map.'))
for v,fl,ty,nm in (('14097DA40','0x200' ,'int','Int'),('14097D8E0','0x400','unsigned int','Uint')):
    mask={'14097DA40':'0x20','14097D8E0':'0x40'}[v]
    s=tw('14097D780',v,('    bool GetBool() const { return Flags() == 0xA; }          // kTrueFlag','    bool Is%s() const { return (Flags() & %s) != 0; }          // k%sFlag\n    %s Get%s() const { return data.n%s; }'%(nm,mask,nm,ty,nm,nm)),
     ('inline bool Get_','inline %s Get_'%ty),('    if (tFound != MemberEnd_%s(pObject))\n        return tFound->value.GetBool();\n    return false;'%v,'    if (tFound != MemberEnd_%s(pObject) && tFound->value.Is%s())\n        return tFound->value.Get%s();\n    return 0;'%(v,nm,nm)),
     ('    bool value;  ','    %s value;  '%ty),('bool value_','%s value_'%ty),('const bool& value','const %s& value'%ty),('    bool value = Get_','    %s value = Get_'%ty))
    out(v,s)
    s2=s.replace('    virtual void Slot0();   // 0x000000014097C7D0\n    virtual void Slot1();   // 0x000000014097E650\n','    const void* pVtbl;                      // 0x00\n').replace(': sName(szName) {}',': pVtbl(g_000000014175F4F8), sName(szName) {}').replace('Parameter_%s(szName), value(value_) {}'%v,'Parameter_%s(szName), value(value_) { pVtbl = g_000000014175F4F8; }'%v).replace('// A named parameter.','extern const char g_000000014175F4F8[];   // 0x000000014175F4F8\n// A named parameter.')
    out(v,s2,'b')
s=tw('140239820','140239BF0',('struct Node{uintptr_t uninitialized;Link','struct Node{Link'))
out('140239BF0',s); out('140239BF0',s.replace('volatile int offset','int offset').replace('// non-original: volatile offset view retains the two observed offset snapshots around link mutation.\n',''),'b')
s=tw('140912CD0','140912E60')
i=s.index('// The value: an empty'); j=s.index('struct Node_')
s=s[:i]+'''// The value: an empty record.
struct Value_140912E60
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
out('140912E60',s); out('140912E60',s.replace('    bool b0C = false;                       // 0x0C\n    bool b0D = false;                       // 0x0D\n','    short n0C = 0;                          // 0x0C\n'),'b')
