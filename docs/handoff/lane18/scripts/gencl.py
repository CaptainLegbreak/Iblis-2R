# gencl.py: write a callable clone/move candidate.
# usage from python: gen(va, fin, members, form, nid, move, desc)
# members: list of (offset, kind, arg) kinds: 'pay' arg=(TypeName, ctorVA, size), 'str', 'q'
import os
def gen(va, fin, members, form, nid=False, move=False, desc=''):
    types=[]; decls=[]; fields=[]; copy=[]
    usestr=any(k=='str' for _,k,_ in members)
    if usestr: decls.append('void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0\n')
    off=0; n=0
    for o,k,a in members:
        if o>off: fields.append(f'    char unk0x{off:X}[0x{o:X} - 0x{off:X}];\n')
        if k=='pay':
            t,cva,sz=a
            ref = f'{t}&& other' if move else f'const {t}& other'
            if t not in [x[0] for x in types]:
                types.append((t, f'struct {t}\n{{\n    void* aData[0x{sz:X} / 8];\n\n    {t}({ref});   // 0x0000000{cva}\n}};\n'))
            nm=f't{t.split("_")[0]}{o:X}'
            fields.append(f'    {t} {nm};'.ljust(44)+f'// 0x{o:02X}\n')
            if move: copy.append(f'    new (&pTo->{nm}) {t}(static_cast<{t}&&>(pFrom->{nm}));\n')
            else: copy.append(f'    new (&pTo->{nm}) {t}(pFrom->{nm});\n')
            off=o+sz
        elif k=='str':
            fields.append(f'    unsigned long long aText{o:X}[5];'.ljust(44)+f'// 0x{o:02X}  string: data 0x00, length 0x08\n')
            copy.append(f'    sub_000000014005CDA0(pTo->aText{o:X}, (const void*)pFrom->aText{o:X}[0], pFrom->aText{o:X}[1]);\n')
            off=o+0x28
        elif k=='i':
            fields.append(f'    int n{o:X};'.ljust(44)+f'// 0x{o:02X}\n')
            copy.append(f'    pTo->n{o:X} = pFrom->n{o:X};\n'); off=o+4
        elif k=='b':
            fields.append(f'    bool b{o:X};'.ljust(44)+f'// 0x{o:02X}\n')
            copy.append(f'    pTo->b{o:X} = pFrom->b{o:X};\n'); off=o+1
        elif k=='qmove':
            fields.append(f'    void* p{o:X};'.ljust(44)+f'// 0x{o:02X}\n')
            copy.append(f'    pTo->p{o:X} = pFrom->p{o:X};\n    pFrom->p{o:X} = nullptr;\n'); off=o+8
        elif k=='q':
            fields.append(f'    void* p{o:X};'.ljust(44)+f'// 0x{o:02X}\n')
            copy.append(f'    pTo->p{o:X} = pFrom->p{o:X};\n'); off=o+8
    c='const ' if not move else ''
    s=''.join(decls)+''.join(t[1] for t in types)
    if any(k=='pay' for _,k,_ in members):
        s+='typedef unsigned long long size_t;\ninline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept\n{\n    (void)nSize;\n    return pWhere;\n}\n'
    s+=f'extern void* g_0000000141717548[];   // 0x0000000141717548\nextern void* g_0000000{fin}[];   // 0x0000000{fin}\n\n'
    s+=f'struct Bound_{va}\n{{\n'+''.join(fields)+'};\n'
    s+=f'struct Event{va}\n{{\n    void** pVTable;                         // 0x00\n'
    if nid: s+=f'    unsigned long long nId;                 // 0x08\n    Bound_{va} tBound;                     // 0x10\n}};\n\n'
    else: s+=f'    Bound_{va} tBound;                     // 0x08\n}};\n\n'
    verb='Move' if move else 'Copy'
    s+=f'__forceinline void {verb}Bound_{va}(Bound_{va}* pTo, {c}Bound_{va}* pFrom)\n{{\n'+''.join(copy)+'}\n\n'
    if form=='make':
        if nid:
            s+=f'struct Source_{va}\n{{\n    unsigned long long nId;                 // 0x00\n    Bound_{va} tBound;                     // 0x08\n}};\n\n'
            src=f'Source_{va}'; bnd='&pSource->tBound'
        else:
            src=f'Bound_{va}'; bnd='pSource'
        s+=f'// {desc}\n// 0x0000000{va}\nEvent{va}* sub_0000000{va}(Event{va}* pEvent, {c}{src}* pSource)\n{{\n    pEvent->pVTable = g_0000000141717548;\n'
        if nid: s+='    pEvent->nId = pSource->nId;\n'
        s+=f'    {verb}Bound_{va}(&pEvent->tBound, {bnd});\n    pEvent->pVTable = g_0000000{fin};\n    return pEvent;\n}}\n'
        open(f'/home/claude/iblis-2r/work/{va}/candidate.cpp','w').write(s); return
    s+=f'// {desc}\n// 0x0000000{va}\nEvent{va}* sub_0000000{va}({c}Event{va}* pThis, Event{va}* pWhere)\n{{\n'
    if form=='local':
        s+=f'    {c}Bound_{va}* pFrom = &pThis->tBound;\n    pWhere->pVTable = g_0000000141717548;\n'
        if nid: s+='    pWhere->nId = pThis->nId;\n'
        s+=f'    {verb}Bound_{va}(&pWhere->tBound, pFrom);\n'
    else:
        s+='    pWhere->pVTable = g_0000000141717548;\n'
        if nid: s+='    pWhere->nId = pThis->nId;\n'
        s+=f'    {verb}Bound_{va}(&pWhere->tBound, &pThis->tBound);\n'
    s+=f'    pWhere->pVTable = g_0000000{fin};\n    return pWhere;\n}}\n'
    open(f'/home/claude/iblis-2r/work/{va}/candidate.cpp','w').write(s)
