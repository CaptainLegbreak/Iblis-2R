exec(open('/home/claude/s/vb6.py').read().split("MV='''")[0])
STR=Fn('140BB4BD0').decl()+'''struct StringView_140237810;
struct String_140237810;
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810
template <class T> struct OneMember { T v; };
// A string that owns its storage unless the capacity is negative.
struct Inner_14051EDB0
{
    char* pData;                 // 0x00
    unsigned long long nSize;    // 0x08
    long long nCapacity;         // 0x10
    char aBuffer[0x40];          // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    Inner_14051EDB0(const Inner_14051EDB0& tOther) { sub_0000000140237810(reinterpret_cast<String_140237810*>(this), reinterpret_cast<const StringView_140237810*>(&tOther)); }
    static void Drop(void* p) { sub_0000000140BB4BD0()->Free(p); }
    ~Inner_14051EDB0()
    {
        if (nCapacity >= 0)
        {
@0@        }
    }
};
'''
A=set(sys.argv[1:])
T57=open('/home/claude/iblis-2r/queue/matched/14057D790/candidate.cpp').read().split('static_assert')
e('1405C0570','Record_57D790',T57[0].replace('fD4;}','fD4;\n    Record_57D790(const Record_57D790& tOther);\n}')+'// 0x000000014057D790\nstatic __declspec(noinline) Record_57D790*sub_0'+T57[1].split('Record_57D790*sub_0',1)[1]+'\nFORCE Record_57D790::Record_57D790(const Record_57D790& tOther) { sub_000000014057D790(this, &tOther); }\n'.replace('FORCE','__forceinline'),[['']],Ps=['nnn'],arg='c',umove='inline',copyr='loop',change='inline')
B='''struct Vector3 { float x, y, z; };
struct {E}
{
    Inner_14051EDB0 tName;   // 0x00
    int nValue;              // 0x58
    Vector3 tValue;          // 0x5C
    @1@
};
'''
e('1405C0370','Element_1405C0FD0','struct IAllocator_415AEB00\n{\n    virtual void Slot0();\n    virtual void Slot1();\n    virtual void Slot2();\n    virtual void Slot3();\n    virtual void Free(void* pMemory);\n};\n'+STR+B.replace('{E}','Element_1405C0FD0'),[['            const OneMember<char*> pOld = {pData}; sub_0000000140BB4BD0()->Free(pOld.v);','            void* pMemory = pData; sub_0000000140BB4BD0()->Free(pMemory);','            char* const& p = pData; char* q = p; sub_0000000140BB4BD0()->Free(q);','OneMember<char*> pOld = {pData}; sub_0000000140BB4BD0()->Free(pOld.v);','            Drop(pData);','OneMember<char*> pOld; pOld.v = pData; sub_0000000140BB4BD0()->Free(pOld.v);','const OneMember<char*>& pOld = {pData}; sub_0000000140BB4BD0()->Free(pOld.v);'],['']],Ps=PA,arg='m',umove='1405C0FD0',copyr='loop',change='inline')
e('1405C07F0','Element_1405C1050','struct IAllocator_415AEB00\n{\n    virtual void Slot0();\n    virtual void Slot1();\n    virtual void Slot2();\n    virtual void Slot3();\n    virtual void Free(void* pMemory);\n};\n'+STR+B.replace('{E}','Element_1405C1050'),[['            const OneMember<char*> pOld = {pData}; sub_0000000140BB4BD0()->Free(pOld.v);','            void* pMemory = pData; sub_0000000140BB4BD0()->Free(pMemory);','            char* const& p = pData; char* q = p; sub_0000000140BB4BD0()->Free(q);','OneMember<char*> pOld = {pData}; sub_0000000140BB4BD0()->Free(pOld.v);','            Drop(pData);','OneMember<char*> pOld; pOld.v = pData; sub_0000000140BB4BD0()->Free(pOld.v);','const OneMember<char*>& pOld = {pData}; sub_0000000140BB4BD0()->Free(pOld.v);'],['bool bValue;']],Ps=PA,arg='m',umove='1405C1050',copyr='loop',change='inline')
e('1405B5CE0','Record_1405BB400',STR.split('    static void Drop')[0]+'''};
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
'''+Fn('140561100').decl()+'''struct Record_1405BB400
{
    Inner_14051EDB0 tFirst;    // 0x00
    Inner_14051EDB0 tSecond;   // 0x58
    bool bFlag;                // 0xB0
    Optional tValue;           // 0xB1

    Record_1405BB400(const Record_1405BB400&) = default;
    Record_1405BB400(Record_1405BB400&&) = default;
    ~Record_1405BB400() { sub_0000000140561100(reinterpret_cast<Object_140561100*>(this)); }
};
''',[['']],Ps=PA,arg='m',umove='1405BB400',copyr='loop',change='inline')
