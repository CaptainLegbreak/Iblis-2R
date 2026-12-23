from atom import w,W
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
s=open('/home/claude/iblis-2r/queue/matched/140535320/candidate.cpp').read()
def mk(v,size,ctor,mv,grow,dt,static):
    t=s
    a=t.index("struct Item_140535320"); b=t.index("// Where new elements go")
    n=(size-8)//8
    item=f'''struct Array_{grow};
void* sub_0000000{grow}(Array_{grow}* pArray, unsigned long long nRequired);   // 0x0000000{grow}

// What an element holds after its first eight bytes.
struct Body_VV
{{
    void* a[{n:#x}];

    Body_VV(Body_VV&& tOther);   // 0x0000000{ctor}
    ~Body_VV();   // 0x0000000{dt}
}};
struct Item_VV
{{
    void* p00;                              // 0x00
    Body_VV t08;                            // 0x08

    Item_VV(Item_VV&& tOther) : p00(tOther.p00), t08(static_cast<Body_VV&&>(tOther.t08)) {{}}
    void MoveFrom(Item_VV& tOther);   // 0x0000000{mv}
}};

'''
    t=t[:a]+item+t[b:]
    i=t.index("    static __forceinline void* Allocate("); j=t.index("    static __forceinline void DestroyRange"); t=t[:i]+t[j:]
    i=t.index("        const unsigned long long nGrown"); j=t.index("        Item_140535320* const pFirst = CopyRange",i)
    t=t[:i]+f"        Item_140535320* const pNew = static_cast<Item_140535320*>(sub_0000000{grow}(reinterpret_cast<Array_{grow}*>(this), nNew));\n"+t[j:]
    t=rep(t,"p->~Item_140535320();","p->~Item_140535320();")
    if static:
        t=rep(t,"            void* const pMemory = pData;\n            sub_0000000140BB4BD0()->Free(pMemory);\n","            void* const pMemory = pData;\n            if (pMemory)\n                g_0000000141D0CEA0.Free(pMemory);\n")
        t=rep(t,"IMemory_140535320* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0\n// iblis: differs the same function, seen through the types this unit names\n","extern IMemory_140535320 g_0000000141D0CEA0;   // 0x0000000141D0CEA0\n")
    i=t.index("struct MemoryTable_140535320"); j=t.index("};\n",i)+3; t=t[:i]+t[j:]
    t=t.replace("VV",v).replace("140535320",v)
    w(v,'a0',t)
    w(v,'a1',t.replace("    unsigned long long nCount = 1;\n    if (nWanted != nCount)\n        __assume(0);   // every caller asks for one\n","    const unsigned long long nCount = 1;\n"))
mk('14053D810',0x2b0,'140538630','1405393F0','140534FB0','140530660',0)
mk('140979FE0',0x130,'14097B540','140979E50','14097A680','1409696A0',1)
