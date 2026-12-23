from atom import w,W
v='1408C46A0'; T='Element_'+v
s=open('/home/claude/iblis-2r/queue/matched/1408BF390/candidate.cpp').read()
e=open(f'{W}{v}/a0.cpp').read()
el=e[e.index(f"struct {T}"):e.index("// The standard allocator")]
a=s.index("struct Obj_14057C9C0"); b=s.index("struct Allocator_1408BF390;")
s=s[:a]+el+s[b:]
s=s.replace("struct Object_14057CA60;\nstruct Vector_1408B7DE0;\nvoid sub_00000001408B7DE0(Vector_1408B7DE0* pVector, Object_14057CA60* pNew, U64 nSize, U64 nCapacity);   // 0x00000001408B7DE0\n","")
s=s.replace("Element_1408BF390",T).replace("1408BF390",v)
s=s.replace("    void* (*pfnAllocate)(Allocator_%s* pThis, U64 nSize, U64 nAlign);\n"%v,"    void* (*pfnAllocate)(Allocator_%s* pThis, U64 nSize, U64 nAlign);\n    void* pfnSlot2;\n    void* pfnSlot3;\n    void (*pfnFree)(Allocator_%s* pThis, void* pMemory);\n"%(v,v))
i=s.index("        sub_00000001408B7E80(nullptr"); j=s.index("\n",i)
s=s[:i]+f"{T}* pDest = pNew;\n        for (const {T}* p = pFirst; p != pLast; ++pDest, ++p)\n            new ((void*)pDest) {T}(*p);"+s[j:]
i=s.index("    sub_00000001408B7DE0("); j=s.index("\n",i)
CH=f'''    if (pFirst)
    {{
        for ({T}* p = pFirst; p != pLast; ++p)
            p->~{T}();
        {T}* const pOld = pFirst;
        Allocator_{v}* pFree = (Allocator_{v}*)sub_00000001406DC3E0();
        if (pOld)
            pFree->pTable->pfnFree(pFree, pOld);
    }}
    pFirst = pNew;
    pLast = pNew + nSize;
    pEnd = pNew + nNewCapacity;'''
s=s[:i]+CH+s[j:]
w(v,'i0',s)
R=f"        pDest = pNewRecord + 1;\n"; assert R in s
L=f"        for ({T}* p = pWhere, *pEndOld = pLast; p != pEndOld; ++pDest, ++p)\n            Move_{v}(pDest, p);\n"; assert L in s
w(v,'i1',s.replace(R,"").replace(L,L.replace("*pEndOld = pLast;","*pEndOld = pLast, *pDest1 = pNewRecord + 1;").replace("pDest,","pDest1,")))
w(v,'i2',s.replace(R,"        pDest = pNew + nWhereOff + 1;\n"))
w(v,'i3',s.replace(R,"        pDest = pNew + nWhereOff;\n").replace(L,f"        for ({T}* p = pWhere, *pEndOld = pLast; p != pEndOld; ++p)\n            Move_{v}(++pDest, p);\n"))
w(v,'i4',s.replace(R,"        const U64 nShift = (U64)(pNewRecord + 1) - (U64)pWhere;\n").replace(L,f"        for ({T}* p = pWhere, *pEndOld = pLast; p != pEndOld; ++p)\n            Move_{v}(({T}*)((U64)p + nShift), p);\n"))
