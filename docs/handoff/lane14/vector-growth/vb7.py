exec(open('/home/claude/s/vb6.py').read().split("MV='''")[0])
STR=Fn('140B3AC60').decl()+'''struct StringView_1401F2B60;
struct String_1401F2B60;
String_1401F2B60* sub_00000001401F2B60(String_1401F2B60* pString, const StringView_1401F2B60* pSource);   // 0x00000001401F2B60
template <class T> struct OneMember { T v; };
// A string that owns its storage unless the capacity is negative.
struct Inner_1404B0A80
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x40];          // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    Inner_1404B0A80(const Inner_1404B0A80& tOther) { sub_00000001401F2B60(reinterpret_cast<String_1401F2B60*>(this), reinterpret_cast<const StringView_1401F2B60*>(&tOther)); }
    static void Drop(void* p) { sub_0000000140B3AC60()->Free(p); }
    ~Inner_1404B0A80()
    {
        if (nCapacity >= 0)
        {
@0@        }
    }
};
'''
A=set(sys.argv[1:])
T57=open('/home/claude/iblis-2r/queue/matched/14050ED80/candidate.cpp').read().split('static_assert')
e('140551B00','Record_57D790',T57[0].replace('fD4;}','fD4;\n    Record_57D790(const Record_57D790& tOther);\n}')+'// 0x000000014050ED80\nstatic __declspec(noinline) Record_57D790*sub_0'+T57[1].split('Record_57D790*sub_0',1)[1]+'\nFORCE Record_57D790::Record_57D790(const Record_57D790& tOther) { sub_000000014050ED80(this, &tOther); }\n'.replace('FORCE','__forceinline'),[['']],Ps=['nnn'],arg='c',umove='inline',copyr='loop',change='inline')
B='''struct Vector3 { float x, y, z; };
struct {E}
{
    Inner_1404B0A80 tName;   // 0x00
    int nValue;              // 0x58
    Vector3 tValue;          // 0x5C
    @1@
};
'''
e('140551900','Element_140552560','struct IAllocator_415AEB00\n{\n    virtual void Slot0();\n    virtual void Slot1();\n    virtual void Slot2();\n    virtual void Slot3();\n    virtual void Free(void* pMemory);\n};\n'+STR+B.replace('{E}','Element_140552560'),[['            const OneMember<char*> pOld = {pData}; sub_0000000140B3AC60()->Free(pOld.v);','            void* pMemory = pData; sub_0000000140B3AC60()->Free(pMemory);','            char* const& p = pData; char* q = p; sub_0000000140B3AC60()->Free(q);','OneMember<char*> pOld = {pData}; sub_0000000140B3AC60()->Free(pOld.v);','            Drop(pData);','OneMember<char*> pOld; pOld.v = pData; sub_0000000140B3AC60()->Free(pOld.v);','const OneMember<char*>& pOld = {pData}; sub_0000000140B3AC60()->Free(pOld.v);'],['']],Ps=PA,arg='m',umove='140552560',copyr='loop',change='inline')
e('140551D80','Element_1405525E0','struct IAllocator_415AEB00\n{\n    virtual void Slot0();\n    virtual void Slot1();\n    virtual void Slot2();\n    virtual void Slot3();\n    virtual void Free(void* pMemory);\n};\n'+STR+B.replace('{E}','Element_1405525E0'),[['            const OneMember<char*> pOld = {pData}; sub_0000000140B3AC60()->Free(pOld.v);','            void* pMemory = pData; sub_0000000140B3AC60()->Free(pMemory);','            char* const& p = pData; char* q = p; sub_0000000140B3AC60()->Free(q);','OneMember<char*> pOld = {pData}; sub_0000000140B3AC60()->Free(pOld.v);','            Drop(pData);','OneMember<char*> pOld; pOld.v = pData; sub_0000000140B3AC60()->Free(pOld.v);','const OneMember<char*>& pOld = {pData}; sub_0000000140B3AC60()->Free(pOld.v);'],['bool bValue;']],Ps=PA,arg='m',umove='1405525E0',copyr='loop',change='inline')
e('140547210','Record_14054C930',STR.split('    static void Drop')[0]+'''};
struct Optional
{
    bool bValue;
    bool bSet;

    Optional(const Optional& t) @0@
    {
        bSet = t.bSet;
        if (bSet)
            bValue = t.bValue;
    }
};
'''+Fn('1404F2680').decl()+'''struct Record_14054C930
{
    Inner_1404B0A80 tFirst;    // 0x00
    Inner_1404B0A80 tSecond;   // 0x58
    bool bFlag;                // 0xB0
    Optional tValue;           // 0xB1

    Record_14054C930(const Record_14054C930&) = default;
    Record_14054C930(Record_14054C930&&) = default;
    ~Record_14054C930() { sub_00000001404F2680(reinterpret_cast<Object_1404F2680*>(this)); }
};
''',[['']],Ps=PA,arg='m',umove='14054C930',copyr='loop',change='inline')
