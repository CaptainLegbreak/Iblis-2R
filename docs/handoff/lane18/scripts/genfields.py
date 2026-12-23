# genfields.py VA OUTERVTBL COPYFN FIELDS... : callable with a bound object at +8 (count at 0 copied by COPYFN, then
# plain fields "off:type", copied in order). COPYFN e.g. 1400781C0 or 14008F8C0
import sys
va, ov, cf = sys.argv[1], sys.argv[2], sys.argv[3]
fields = [(int(f.split(':')[0], 16), f.split(':')[1]) for f in sys.argv[4:]]
sz = {'int': 4, 'ptr': 8}
decl = ''; pos = 8; copies = ''
for off, t in fields:
    if off > pos:
        decl += f'    char unk0x{pos:02X}[0x{off:02X} - 0x{pos:02X}];\n'
    name = ('n' if t == 'int' else 'p') + f'{off:02X}'
    decl += f'    {"int" if t == "int" else "void*"} {name};{" " * (30 - len(name))}// 0x{off:02X}\n'
    copies += f'    pTo->{name} = pFrom->{name};\n'
    pos = off + sz[t]
print(f'''extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000{ov}[];   // 0x0000000{ov}

void sub_0000000{cf}(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x0000000{cf}

struct Bound_{va}
{{
    unsigned long long nValue;              // 0x00
{decl}}};

struct Callable_{va}
{{
    void** pVtbl;                           // 0x00
    Bound_{va} tBound;                      // 0x08
}};

__forceinline void CopyBound_{va}(Bound_{va}* pTo, const Bound_{va}* pFrom)
{{
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_0000000{cf}(pCount, &pFrom->nValue);
{copies}}}

// Copies the callable into pWhere: the bound value and its captured fields.
// 0x0000000{va}
Callable_{va}* sub_0000000{va}(const Callable_{va}* pThis, Callable_{va}* pWhere)
{{
    const Bound_{va}* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_{va}(&pWhere->tBound, pFrom);
    pWhere->pVtbl = g_0000000{ov};
    return pWhere;
}}''')
