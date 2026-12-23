exec(open('/home/claude/s/vx.py').read()); A=set(sys.argv[1:])
def g(v,*a,**k):
    if not A or v in A: tryp(v,*a,**k)
for v,s,cp,dr,um,ch in (('1405C7900',0x70,'1405C77F0','1405971E0','1405D0E60','1405D0DD0'),('1405C8680',0x68,'1405C8590','140597430','1405D1240','1405D11B0'),('1405C6CC0',0x6a0,'1405C6B50','1405974B0','1405D1380','1405D12F0'),('1408C8F70',0x290,'1408C55B0','1405B70D0','1408C9850','1408B8160'),('1405C69E0',0x28,'1405C6900',None,'1405D0D60','1405D0CC0')):
    g(v,'Value_'+v,opaque('Value_'+v,s,copy='decl',move='decl',dtor=bool(dr)),construct=(cp,'c'),copyr='inline',umove=um,change=ch,drange=dr)
g('1408BF750','Pair_1408BF750','''struct Array_1408BF750;
void sub_00000001405A3640(Array_1408BF750* pThis, const Array_1408BF750* pOther);   // 0x00000001405A3640
struct Array_1408BF750
{
    void* pFirst = nullptr;
    void* pLast = nullptr;
    void* pEnd = nullptr;

    Array_1408BF750(const Array_1408BF750& tOther) { sub_00000001405A3640(this, &tOther); }
    Array_1408BF750(Array_1408BF750&& tOther);
    ~Array_1408BF750();
};
struct Pair_1408BF750
{
    Array_1408BF750 tFirst;                 // 0x00
    Array_1408BF750 tSecond;                // 0x18
};
''',copyr='1408B7FF0',umove='1408C1A50',change='1408B7F50')
