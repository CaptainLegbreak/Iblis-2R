exec(open('docs/handoff/lane27/base.py').read())
import re
g=lambda v,f: open(f'work/{v}/{f}.cpp').read()
base=g('1414F1420','d'); W0='1414F1420'
def mk(v,kt,node,val,init,name='a',extra=''):
    s=base
    s=S(s,('    U64 nKey;                               // 0x20\n    Value_1414F1420 tValue;                 // 0x28\n',node),
      ('        const U64 nKey = *pKey;\n        U64 nNodeKey;\n',f'        const {kt} nKey = *pKey;\n        {kt} nNodeKey;\n'),
      ('        pNew->tValue.p00 = nullptr;\n',init))
    i=s.index('struct Value_1414F1420\n'); j=s.index('struct MapNode_1414F1420\n')
    s=s[:i]+val+s[j:]
    s=s.replace('const U64* pKey',f'const {kt}* pKey')
    out(v,s.replace('1414F1420',v),name)
mk('140D1AB10','unsigned int','    unsigned int nKey;                      // 0x20\n    Value_1414F1420 tValue;                 // 0x24\n','struct Value_1414F1420\n{\n    int n00;                                // 0x00\n};\n','        pNew->tValue.n00 = 0;\n')
STR='''struct Value_1414F1420
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18
    __forceinline Value_1414F1420()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000Full;
        aBuffer[0] = 0;
    }
};
'''
mk('140A903A0','int','    int nKey;                               // 0x20\n    Value_1414F1420 tValue;                 // 0x28\n',STR,'        new (&pNew->tValue) Value_1414F1420;\n')
mk('140C69950','U64','    U64 nKey;                               // 0x20\n    Value_1414F1420 tValue;                 // 0x28\n',STR.replace('Value_1414F1420','String_1414F1420')+'''extern void* g_00000001417CE390[];   // 0x00000001417CE390
struct Object_1414F1420
{
    void* pVtbl;                            // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    char pad28[8];
    String_1414F1420 tText;                 // 0x30
    __forceinline Object_1414F1420() : p08(nullptr), p10(nullptr), p18(nullptr), p20(nullptr) { pVtbl = g_00000001417CE390; }
};
struct Value_1414F1420
{
    void* p00;                              // 0x00
    String_1414F1420 tName;                 // 0x08
    Object_1414F1420 tObject;               // 0x30
};
''','        new (&pNew->tValue) Value_1414F1420();\n')
# pair key
s=base; v='140A602D0'
s=S(s,('    U64 nKey;                               // 0x20\n    Value_1414F1420 tValue;                 // 0x28\n','    Key_1414F1420 tKey;                     // 0x20\n    Value_1414F1420 tValue;                 // 0x30\n'),
 ('struct Value_1414F1420\n','''// Two numbers; one key is less than another when both of its numbers are.
struct Key_1414F1420
{
    U64 nFirst;                             // 0x00
    U64 nSecond;                            // 0x08
};
__forceinline bool IsLess(const Key_1414F1420& a, const Key_1414F1420& b) { return a.nFirst < b.nFirst && a.nSecond < b.nSecond; }
struct Value_1414F1420
'''),('    void* p00;                              // 0x00\n','    void* p00;                              // 0x00\n    void* p08;                              // 0x08\n    void* p10;                              // 0x10\n'),
 ('        const U64 nKey = *pKey;\n        U64 nNodeKey;\n','        bool bLess;\n'),('            nNodeKey = pNode->nKey;\n            pParent = pNode;\n            pNode = nKey < nNodeKey ? pNode->pLeft : pNode->pRight;\n','            pParent = pNode;\n            bLess = IsLess(*pKey, pNode->tKey);\n            pNode = bLess ? pNode->pLeft : pNode->pRight;\n'),
 ('        if (nKey >= nNodeKey)\n','        if (!bLess)\n'),('            if (nKey <= nNodeKey)\n','            if (!IsLess(pParent->tKey, *pKey))\n'),
 ('        if (pExisting->nKey >= *pKey)\n','        if (!IsLess(pExisting->tKey, *pKey))\n'),('        pNew->nKey = *pKey;\n','        pNew->tKey = *pKey;\n'),('        pNew->tValue.p00 = nullptr;\n','        pNew->tValue.p00 = nullptr;\n        pNew->tValue.p08 = nullptr;\n        pNew->tValue.p10 = nullptr;\n'))
s=s.replace('const U64* pKey','const Key_1414F1420* pKey')
out(v,s.replace('1414F1420',v),'a')
