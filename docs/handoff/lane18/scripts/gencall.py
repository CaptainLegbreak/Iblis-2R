# gencall.py VA KIND VTBL  KIND: clone (this,where; text+value) | clone_int (this,where; text,int@0x40,value@0x48)
#                            | make_int (where,source; text,int src0x38->0x40, value src0x40->0x48)
import sys
va, kind, vt = sys.argv[1], sys.argv[2], sys.argv[3]
n = va
has_int = kind in ('clone_int', 'make_int')
s = f'''extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000{vt}[];   // 0x0000000{vt}

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0

struct Callable_{n}
{{
    void** pVtbl;                           // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10
    unsigned long long aText[5];            // 0x18  string: data 0x18, length 0x20
'''
if has_int:
    s += '''    int nArg;                               // 0x40
    char unk0x44[0x48 - 0x44];
    unsigned long long nValue;              // 0x48
};
'''
else:
    s += '''    unsigned long long nValue;              // 0x40
};
'''
if kind == 'make_int':
    s += f'''
struct Source_{n}
{{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    const char* pText;                      // 0x10
    unsigned long long nTextLength;         // 0x18
    char unk0x20[0x38 - 0x20];
    int nArg;                               // 0x38
    char unk0x3C[0x40 - 0x3C];
    unsigned long long nValue;              // 0x40
}};

// Builds the callable from its bound arguments: two pointers, a copy of the text, the int and the value.
// 0x0000000{va}
Callable_{n}* sub_0000000{va}(Callable_{n}* pWhere, const Source_{n}* pSource)
{{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pSource->pFirst;
    pWhere->pSecond = pSource->pSecond;
    sub_000000014005CDA0(pWhere->aText, pSource->pText, pSource->nTextLength);
    pWhere->nArg = pSource->nArg;
    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_00000001400781C0(pValue, &pSource->nValue);
    pWhere->pVtbl = g_0000000{vt};
    return pWhere;
}}
'''
else:
    s += f'''
// Copies the callable into pWhere: the two pointers, the text{", the int" if has_int else ""} and the value.
// 0x0000000{va}
Callable_{n}* sub_0000000{va}(const Callable_{n}* pThis, Callable_{n}* pWhere)
{{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pThis->pFirst;
    pWhere->pSecond = pThis->pSecond;
    sub_000000014005CDA0(pWhere->aText, (const void*)pThis->aText[0], pThis->aText[1]);
''' + ('''    pWhere->nArg = pThis->nArg;
''' if has_int else '') + f'''    unsigned long long* pValue = &pWhere->nValue;
    *pValue = 1;
    sub_00000001400781C0(pValue, &pThis->nValue);
    pWhere->pVtbl = g_0000000{vt};
    return pWhere;
}}
'''
print(s, end='')
