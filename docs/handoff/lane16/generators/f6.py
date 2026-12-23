import itertools
H='''inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
struct NameId_140F6CD50
{
    int nId;                                // 0x00
};
// A shared text.
struct SharedText_140F6CD50
{
    char aUnk00[0x10];
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aUnk14[0xC];                       // 0x14
    union                                   // 0x20
    {
        const char* pFar;
        char aNear[1];
    };
};
struct Text_140F6CD50
{
    SharedText_140F6CD50* p;                // 0x00

    __forceinline int Length() const { return p ? p->nLength & 0x3FFFFFFF : 0; }
    __forceinline const char* Data() const
    {
        const char* x = nullptr;
        if (p)
        {
%s
        }
        return x;
    }
};
void sub_00000001407E6720(NameId_140F6CD50* pId, const char* pText, int nLength);   // 0x00000001407E6720
// iblis: differs here the result is a 4-byte name id, not a string
// A name and the kind of its value.
struct Slot_140F6CD50
{
    NameId_140F6CD50 tName;                 // 0x00
    int nKind;                              // 0x04

    __forceinline Slot_140F6CD50() : nKind(0x25) { tName.nId = 0; }
};
struct Array_1407E61B0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0
struct Slots_140F6CD50 : Array_1407E61B0
{
    __forceinline bool Ensure(unsigned int n)
    {
        if (!nCapacity)
            return sub_00000001407E61B0(this, n);
        if (n > nCapacity)
        {
            unsigned int nGrow;
            if (!n)
                nGrow = 8;
            else
            {
                nGrow = n + 8 + (n >> 1);
                if (nGrow < n)
                    return false;
            }
            if (!sub_00000001407E61B0(this, nGrow))
                return false;
        }
        return true;
    }
    __forceinline bool Resize(unsigned int n)
    {
        const unsigned int nOld = nSize;
        if (n > nOld)
        {
            if (!Ensure(n))
                return false;
            Slot_140F6CD50* pEnd = (Slot_140F6CD50*)pData + n;
            for (long long i = (int)(nOld - n); i < 0; ++i)
                new (pEnd + i) Slot_140F6CD50;
        }
        nSize = n;
        return true;
    }
};
struct Input_140F6CD50
{
    char aUnk00[0x50];
    int nIndex;                             // 0x50
    int n54;                                // 0x54
    Text_140F6CD50 tName;                   // 0x58
    int nKind;                              // 0x60
};
struct Inputs_140F6CD50
{
    char aUnk00[0x20];
    Slots_140F6CD50 tSlots;                 // 0x20
};
struct Place_140F6CD50
{
    int nIndex;                             // 0x00
    int n04;                                // 0x04
};

// Takes an input's place, and for one of the custom inputs, from 100 on, notes its name and kind. False when there is no
// room for them.
// 0x0000000140F6CD50
bool sub_0000000140F6CD50(Place_140F6CD50* pPlace, const Input_140F6CD50* pInput, Inputs_140F6CD50* pInputs)
{
%s
}
'''
D={'s':'            x = p->aNear;\n            if (p->nLength < 0)\n                x = *(const char* const*)x;','q':'            const char* q = p->aNear;\n            if (p->nLength < 0)\n                q = *(const char* const*)q;\n            x = q;'}
PL={'a':'    const int nIndex = pInput->nIndex;\n    pPlace->nIndex = nIndex;\n    pPlace->n04 = pInput->n54;\n','b':'    pPlace->nIndex = pInput->nIndex;\n    pPlace->n04 = pInput->n54;\n    const int nIndex = pPlace->nIndex;\n'}
CK={'a':'    if (nIndex >= 100)\n    {\n        const unsigned int n = nIndex - 100;\n        if (n >= pInputs->tSlots.nSize)\n        {\n            if (!pInputs->tSlots.Resize(n + 1))\n                return false;\n        }\n@    }\n    return true;'}
W={'a':'''        ((Slot_140F6CD50*)pInputs->tSlots.pData)[n].nKind = pInput->nKind;
        const int nLength = pInput->tName.Length();
        const char* pText = pInput->tName.Data();
        NameId_140F6CD50 tId;
        sub_00000001407E6720(&tId, pText, nLength);
        ((Slot_140F6CD50*)pInputs->tSlots.pData)[n].tName = tId;
''','b':'''        ((Slot_140F6CD50*)pInputs->tSlots.pData)[n].nKind = pInput->nKind;
        ((Slot_140F6CD50*)pInputs->tSlots.pData)[n].tName = Id_140F6CD50(pInput->tName);
'''}
def gen():
    for d,p,c,w in itertools.product(D,PL,CK,W):
        s=H%(D[d],PL[p]+CK[c].replace('@',W[w]))
        if w=='b': s=s.replace("// Takes an input's place","__forceinline NameId_140F6CD50 Id_140F6CD50(const Text_140F6CD50& t)\n{\n    const int nLength = t.Length();\n    const char* pText = t.Data();\n    NameId_140F6CD50 tId;\n    sub_00000001407E6720(&tId, pText, nLength);\n    return tId;\n}\n\n// Takes an input's place",1)
        yield d+p+c+w,s
