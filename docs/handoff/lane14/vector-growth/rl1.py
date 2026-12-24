from rl import *
W=set(sys.argv[1:])
def do(v,*a,**k):
    if not W or v in W: put(v,unit(v,*a,**k))
S=lambda v,b: f'struct Element_{v}\n{{\n    {b}\n}};\n'
for v,b,c in (('14084FE50','int aValues[9];','140846550'),('14084FFC0','int aValues[10];','1408465D0')):
    do(v,'Element_'+v,S(v,b),EB,DB,change=c)
do('140852740','String_14025D300','''struct String_1400357E0;
struct View_1400F2880;
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pView);   // 0x00000001400F2880
struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10  top bit: pData is the local buffer
    char aBuffer[0xA0];                         // 0x18

    String_14025D300(const String_14025D300& tOther) { sub_00000001400F2880(reinterpret_cast<String_1400357E0*>(this), reinterpret_cast<const View_1400F2880*>(&tOther)); }
    String_14025D300(String_14025D300&& tOther);   // 0x000000014025D300
};
''',RM,DR,umine='inline',change='140846710')
