HOOK='''typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

typedef void* (*Realloc_0000000140FBD9C0)(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern Realloc_0000000140FBD9C0 g_0000000141CF8050;   // 0x0000000141CF8050
void* sub_0000000140771CE0(void* pMemory, unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771CE0

inline void* Reallocate(void* pMemory, unsigned long long nSize)
{
    if (!nSize)
    {
        if (pMemory)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pMemory, (int)nSize);
            else
                sub_0000000140771F10(pMemory, (int)nSize);
        }
        return nullptr;
    }
    if (g_0000000141CF8050)
        return g_0000000141CF8050(pMemory, nSize, 8, 0);
    return sub_0000000140771CE0(pMemory, nSize, 8, 0);
}

'''
NONE='extern int g_0000000141C48F60;   // 0x0000000141C48F60\n\n'
LOCK='''typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

'''
def setcap(callee,size):
    if callee: return '        return sub_0000000%s(this, nCount);\n'%callee
    return '''        void* pNew = Reallocate(pData, (unsigned long long)nCount * %s);
        if (!pNew)
            return false;
        pData = (Element*)pNew;
        nCapacity = nCount;
        return true;
'''%size
def array(name,elem,callee=None,size='sizeof(Element)',inside=True,value='const Element& tValue',new='new (pSlot) Element(tValue);',reserve=False,add=True):
    pre='struct %s;\nbool sub_0000000%s(%s* pArray, unsigned int nCount);   // 0x0000000%s\n\n'%(name,callee,name,callee) if callee else ''
    o=pre+'''// A growable array: grown by half plus 8 when full.
struct %s
{
    typedef %s Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    bool SetCapacity(unsigned int nCount)
    {
%s    }
'''%(name,elem,setcap(callee,size))
    grow='''            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return NO;
            }
            if (!SetCapacity(nGrow))
                return NO;
'''
    n='            unsigned int nNewSize = nIndex + 1;\n'
    if add: o+='''
    int Add(%s)
    {
        unsigned int nIndex = nSize;
%s        if (nIndex >= nCapacity)
        {
%s%s        }
        nSize = %s;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            %s
        return nIndex;
    }
'''%(value,'' if inside else n[4:],n if inside else '',grow.replace('NO','g_0000000141C48F60'),'nIndex + 1' if inside else 'nNewSize',new)
    if inside=='g':
        i=o.index('        if (nIndex >= nCapacity)\n        {'); j=o.index('        nSize = nIndex + 1;')
        o=o[:i]+'''        unsigned int nNewSize = nIndex + 1;
        if (nIndex >= nCapacity && !Grow(nNewSize))
            return g_0000000141C48F60;
        nSize = nNewSize;
'''+o[j+len('        nSize = nIndex + 1;\n'):]
        o=o.replace('''
    int Add(''','''
    bool Grow(unsigned int nNewSize)
    {
        unsigned int nGrow;
        if (!nNewSize)
            nGrow = nNewSize + 8;
        else
        {
            nGrow = nNewSize + 8 + (nNewSize >> 1);
            if (nGrow < nNewSize)
                return false;
        }
        return SetCapacity(nGrow);
    }

    int Add(''')
    if reserve: o+='''
    bool Reserve(unsigned int nNewSize)
    {
        unsigned int nGrow;
        if (!nCapacity)
            nGrow = nNewSize;
        else if (nNewSize <= nCapacity)
            return true;
        else if (!nNewSize)
            nGrow = nNewSize + 8;
        else
        {
            nGrow = nNewSize + 8 + (nNewSize >> 1);
            if (nGrow < nNewSize)
                return false;
        }
        return SetCapacity(nGrow);
    }
'''+reserve
    import re
    o=re.sub(r'\n    (bool|int|void|Index_\w+) (SetCapacity|Grow|Reserve|SetSize|Add)\(',r'\n    __forceinline \1 \2(',o)
    return o+'};\n\n'
