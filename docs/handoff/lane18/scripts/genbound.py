# genbound.py VA VALUEVTBL ASSIGNVA NZERO EXTRA(0/1) OUTERVTBL : callable with a bound object at +8 (a held value with a
# vtable and NZERO zeroed pointers, assigned through its member; then the count; then an optional pointer)
import sys
va, vv, fa, nz, ex, ov = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4]), sys.argv[5] == '1', sys.argv[6]
vend = 8 + 8 * nz
fields = ''.join(f'    void* p{8 + 8*i:02X};\n' for i in range(nz))
zero = ''.join(f'    pValue->p{8 + 8*i:02X} = nullptr;\n' for i in range(nz))
cnt = vend
extra_off = 0x48 if nz == 3 else 0x50
s = f'''extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000{vv}[];   // 0x0000000{vv}
extern void* g_0000000{ov}[];   // 0x0000000{ov}

void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0

struct Value_{va}
{{
    void Assign(const Value_{va}* pOther);   // 0x0000000{fa}

    void** pVtable;
{fields}}};

struct Bound_{va}
{{
    Value_{va} tValue;                      // 0x00
    unsigned long long nValue;              // 0x{cnt:02X}
'''
if ex:
    s += f'''    char unk0x{cnt+8:02X}[0x{extra_off:02X} - 0x{cnt+8:02X}];
    void* pExtra;                           // 0x{extra_off:02X}
'''
s += f'''}};

struct Callable_{va}
{{
    void** pVtbl;                           // 0x00
    Bound_{va} tBound;                      // 0x08
}};

__forceinline void CopyBound_{va}(Bound_{va}* pTo, const Bound_{va}* pFrom)
{{
    Value_{va}* pValue = &pTo->tValue;
    pValue->pVtable = g_0000000{vv};
{zero}    pValue->Assign(&pFrom->tValue);
    unsigned long long* pCount = &pTo->nValue;
    *pCount = 1;
    sub_00000001400781C0(pCount, &pFrom->nValue);
''' + ('    pTo->pExtra = pFrom->pExtra;\n' if ex else '') + f'''}}

// Copies the callable into pWhere: the bound held value, the value{" and the pointer" if ex else ""}.
// 0x0000000{va}
Callable_{va}* sub_0000000{va}(const Callable_{va}* pThis, Callable_{va}* pWhere)
{{
    pWhere->pVtbl = g_0000000141717548;
    CopyBound_{va}(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_0000000{ov};
    return pWhere;
}}
'''
print(s, end='')
