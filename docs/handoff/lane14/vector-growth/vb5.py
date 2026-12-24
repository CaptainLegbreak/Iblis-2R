exec(open('/home/claude/s/vx.py').read()); A=set(sys.argv[1:])
def g(v,*a,**k):
    if not A or v in A: tryp(v,*a,**k)
IP='''// An array with room for N elements in place.
template <int nBytes, unsigned long long N> struct InPlaceArray
{
    void* pData;                     // 0x00
    unsigned long long nSize;        // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bInPlace : 1;     // 0x10, bit 63
    alignas(8) char aBuffer[nBytes]; // 0x18

    InPlaceArray()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = N;
        bInPlace = 1;
    }
};
'''
def rec(E,fields,pre=IP): return pre+f'struct {E}\n{{\n{fields}}};\n'
if __name__=='__main__':
    g('14053EE30','Record_14054CED0',rec('Record_14054CED0','''    unsigned int nEntity = 0xFFFFF;      // 0x00
    void* pOwned;                        // 0x08
    int nFirst;                          // 0x10
    int nCount = 0;                      // 0x14
    void* pPad;                          // 0x18
    void* pFirst = nullptr;              // 0x20
    void* pLast = nullptr;               // 0x28
    void* pValue = nullptr;              // 0x30
    InPlaceArray<0x80, 8> tItems;        // 0x38
'''),arg='n',copyr='inline',umove='14054CED0',change='140534630',construct=('140557170','c'))
    g('140595090','Record_1405627D0',rec('Record_1405627D0','''    InPlaceArray<0x680, 8> tItems;       // 0x000
    void* pNext;                         // 0x698
'''),arg='n',copyr='inline',umove='1405627D0',change='140562740',drange='140528B80',construct=('140557FA0','c'))
    g('140595240','Record_1405622B0',rec('Record_1405622B0','''    InPlaceArray<0x48, 4> tItems;        // 0x00
    void* pNext;                         // 0x60
    unsigned int nHash = 0x811C9DC5;     // 0x68
    int nCount;                          // 0x6C
'''),arg='n',copyr='inline',umove='1405622B0',change='140562220',drange='1405288B0',construct=('140558C40','c'))
