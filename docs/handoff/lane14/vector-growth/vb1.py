exec(open('/home/claude/s/vx.py').read()); A=set(sys.argv[1:])
def g(v,*a,**k):
    if not A or v in A: tryp(v,*a,**k)
for v,s,cp,dr,um,ch in (('140558D50',0x70,'140558C40','1405288B0','1405622B0','140562220'),('140559AD0',0x68,'1405599E0','140528B00','140562690','140562600'),('140558110',0x6a0,'140557FA0','140528B80','1405627D0','140562740'),('140857A70',0x290,'1408540B0','140548600','140858350','140846C60'),('140557E30',0x28,'140557D50',None,'1405621B0','140562110')):
    g(v,'Value_'+v,opaque('Value_'+v,s,copy='decl',move='decl',dtor=bool(dr)),construct=(cp,'c'),copyr='inline',umove=um,change=ch,drange=dr)
g('14084E250','Pair_14084E250','''struct Array_14084E250;
void sub_0000000140534D10(Array_14084E250* pThis, const Array_14084E250* pOther);   // 0x0000000140534D10
struct Array_14084E250
{
    void* pFirst = nullptr;
    void* pLast = nullptr;
    void* pEnd = nullptr;

    Array_14084E250(const Array_14084E250& tOther) { sub_0000000140534D10(this, &tOther); }
    Array_14084E250(Array_14084E250&& tOther);
    ~Array_14084E250();
};
struct Pair_14084E250
{
    Array_14084E250 tFirst;                 // 0x00
    Array_14084E250 tSecond;                // 0x18
};
''',copyr='140846AF0',umove='140850550',change='140846A50')
