import sys,re
sys.path.insert(0,'/home/claude/v')
b=open('/home/claude/iblis-2r/work/140FA3050/candidate.cpp').read()
TEXTS=[b];LAB=['base']
def V(l,*r):
    x=b
    for a,c in r: assert a in x,a; x=x.replace(a,c)
    TEXTS.append(x);LAB.append(l)
last='    return sub_00000001407F65C0(this, GetClass()->ppProperties[nIndex], pValue) != 0;\n'
V('cls',(last,'    Class_140FA3050* pClass = GetClass();\n    return sub_00000001407F65C0(this, pClass->ppProperties[nIndex], pValue) != 0;\n'))
V('byref',(last,'    const void* const& rValue = pValue;\n    return sub_00000001407F65C0(this, GetClass()->ppProperties[nIndex], rValue) != 0;\n'))
V('lam',(last,'    return [&] { return sub_00000001407F65C0(this, GetClass()->ppProperties[nIndex], pValue) != 0; }();\n'))
V('setby',('    bool SetRadius(','    __forceinline bool SetByIndex(unsigned int nIndex, const void* pValue);\n    bool SetRadius('),('    const unsigned int nIndex = Index_140FA3050();\n'+last,'    return SetByIndex(Index_140FA3050(), pValue);\n'),('// Sets the property','__forceinline bool Object_140FA3050::SetByIndex(unsigned int nIndex, const void* pValue)\n{\n    return sub_00000001407F65C0(this, GetClass()->ppProperties[nIndex], pValue) != 0;\n}\n\n// Sets the property'))
V('free',('// Sets the property','__forceinline bool SetByIndex(Object_140FA3050* pObject, unsigned int nIndex, const void* pValue)\n{\n    return sub_00000001407F65C0(pObject, pObject->GetClass()->ppProperties[nIndex], pValue) != 0;\n}\n\n// Sets the property'),('    const unsigned int nIndex = Index_140FA3050();\n'+last,'    return SetByIndex(this, Index_140FA3050(), pValue);\n'))
V('noinl',('__forceinline unsigned int Index_','inline unsigned int Index_'))
V('epochref',('    if (g_0000000141F719BC > _Init','    const int nEpoch = _Init_thread_epoch;\n    if (g_0000000141F719BC > _Init'),('719BC > _Init_thread_epoch','719BC > nEpoch'))
V('lt',('g_0000000141F719BC > _Init_thread_epoch','_Init_thread_epoch < g_0000000141F719BC'))
b=TEXTS[LAB.index('base')]
B1=b; TEXTS=[];LAB=[]
def V(l,*r):
    x=B1
    for a,c in r: assert a in x,a; x=x.replace(a,c)
    TEXTS.append(x);LAB.append(l)
V('base')
V('cls',(last,'    Class_140FA3050* pClass = GetClass();\n    return sub_00000001407F65C0(this, pClass->ppProperties[nIndex], pValue) != 0;\n'))
V('props',(last,'    void** ppProperties = GetClass()->ppProperties;\n    return sub_00000001407F65C0(this, ppProperties[nIndex], pValue) != 0;\n'))
V('prop',(last,'    void* pProperty = GetClass()->ppProperties[nIndex];\n    return sub_00000001407F65C0(this, pProperty, pValue) != 0;\n'))
V('ret',(last,'    const unsigned char bSet = sub_00000001407F65C0(this, GetClass()->ppProperties[nIndex], pValue);\n    return bSet != 0;\n'))
V('getprop',('    void** ppProperties;                    // 0x30\n','    void** ppProperties;                    // 0x30\n\n    __forceinline void* GetProperty(unsigned int n) const { return ppProperties[n]; }\n'),(last,'    return sub_00000001407F65C0(this, GetClass()->GetProperty(nIndex), pValue) != 0;\n'))
V('arrop',('    void** ppProperties;                    // 0x30\n','    struct Array { void** p; unsigned int n; __forceinline void*& operator[](unsigned int i) { return p[i]; } } tProperties;   // 0x30\n'),(last,'    return sub_00000001407F65C0(this, GetClass()->tProperties[nIndex], pValue) != 0;\n'))
V('refarr',(last,'    void**& rProperties = GetClass()->ppProperties;\n    return sub_00000001407F65C0(this, rProperties[nIndex], pValue) != 0;\n'))
V('refel',(last,'    void*& rProperty = GetClass()->ppProperties[nIndex];\n    return sub_00000001407F65C0(this, rProperty, pValue) != 0;\n'))
V('arrget',('    void** ppProperties;                    // 0x30\n','    struct Array { void** p; unsigned int n; __forceinline void*& operator[](unsigned int i) { return p[i]; } __forceinline Array& Self() { return *this; } } tProperties;   // 0x30\n    __forceinline Array& Properties() { return tProperties; }\n'),(last,'    return sub_00000001407F65C0(this, GetClass()->Properties()[nIndex], pValue) != 0;\n'))
V('handle',('    void** ppProperties;                    // 0x30\n','    struct Ref { void* p; __forceinline void* Get() const { return p; } };\n    Ref* pProperties;                       // 0x30\n'),(last,'    return sub_00000001407F65C0(this, GetClass()->pProperties[nIndex].Get(), pValue) != 0;\n'))
V('fnref',(last,'    return SetRef(this, GetClass()->ppProperties[nIndex], pValue);\n'),('// Sets the property','__forceinline bool SetRef(Object_140FA3050* pObject, void* const& rProperty, const void* pValue) { return sub_00000001407F65C0(pObject, rProperty, pValue) != 0; }\n\n// Sets the property'))
