import sys
def callee(va, ty, conv='(double)*pSample', static=False, cond='*pAverage == 0.0', flip=False, first=None):
    v = '%X' % va; S = 'Stats_' + v
    body = f'''// Folds one sample into a running record: a halving average, the smallest and largest non-zero sample, and a total
// that adds the sample itself in mode 1 and a count of one otherwise.
struct {S}
{{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
}};

// The fold itself, over the record's four values.
inline void Accumulate(double* pAverage, double* pMin, double* pMax, double* pTotal, double dValue, int nMode)
{{
    if ({cond})
        *pAverage = dValue;
    else
        *pAverage = (*pAverage + dValue) * 0.5;
    if (*pMin > dValue || *pMin == 0.0)
        *pMin = dValue;
    if (dValue > *pMax)
        *pMax = dValue;
    double dTotal = *pTotal;
    if (nMode != 1)
        dValue = 1.0;
    *pTotal = dTotal + dValue;
}}

// 0x{va:016X}
{'static __declspec(noinline) ' if static else ''}void sub_{va:016X}(const {ty}* pSample, {S}* pStats, int nMode)
{{
{'    '+first+chr(10) if first else ''}    Accumulate(&pStats->dAverage, &pStats->dMin, &pStats->dMax, &pStats->dTotal, {conv}, nMode);
}}
'''
    return body
def caller(va, cal, ty, off, form=0, cs=None, sname=None):
    v = '%X' % va; b = cs or callee(cal, ty, static=True); S = 'Stats_%X' % cal
    b = b.replace('''    double dTotal;                      // 0x18
};''', f'''    double dTotal;                      // 0x18

    {'__forceinline ' if form & 4 else ''}void Reset()
    {{
        dAverage = 0.0;
        dMin = 0.0;
        dMax = 0.0;
        dTotal = 0.0;
    }}
}};''')
    f = form & 3
    if f == 0: body = f'''    {S}* pStats = &pThis->tStats;
    const {S} tStats = *pStats;
    pStats->Reset();
    const int nMode = pThis->nMode;
    *pResult = tStats;
    sub_{cal:016X}(&pThis->tValue, pStats, nMode);
'''
    if f == 1: body = f'''    const {S} tStats = pThis->tStats;
    pThis->tStats.Reset();
    const int nMode = pThis->nMode;
    *pResult = tStats;
    sub_{cal:016X}(&pThis->tValue, &pThis->tStats, nMode);
'''
    if f == 2: body = f'''    {S}* pStats = &pThis->tStats;
    const {S} tStats = *pStats;
    pStats->Reset();
    *pResult = tStats;
    sub_{cal:016X}(&pThis->tValue, pStats, pThis->nMode);
'''
    return b + f'''
struct Object_{v}
{{
    unsigned char aUnknown000[0xB8];
    {S} tStats;                          // 0xB8
    unsigned char aUnknownD8[0x48];
    int nMode;                          // 0x120
    unsigned char aUnknown124[0x{off-0x124:X}];
    {ty} tValue;                        // 0x{off:X}
}};

// Hands out the record so far, clears it and starts the next one with the current value.
// 0x{va:016X}
{S}* sub_{va:016X}(Object_{v}* pThis, {S}* pResult)
{{
{body}    return pResult;
}}
'''

def member(va, cal, ty, off, cs=None):
    b = caller(va, cal, ty, off, 2, cs); S = 'Stats_%X' % cal; O = 'Object_%X' % va; f = 'sub_%016X' % va
    b = b.replace(f'{S}* {f}({O}* pThis, {S}* pResult)', f'{S} {O}::{f}()').replace('    *pResult = tStats;\n', '').replace('return pResult', 'return tStats').replace('pThis->', '')
    return b.replace(f'// 0x{off:X}\n}};', f'// 0x{off:X}\n\n    {S} {f}();\n}};')
