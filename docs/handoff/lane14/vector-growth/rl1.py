from rl import *
W=set(sys.argv[1:])
def do(v,*a,**k):
    if not W or v in W: put(v,unit(v,*a,**k))
S=lambda v,b: f'struct Element_{v}\n{{\n    {b}\n}};\n'
for v,b,c in (('1408C1350','int aValues[9];','1408B7A50'),('1408C14C0','int aValues[10];','1408B7AD0')):
    do(v,'Element_'+v,S(v,b),EB,DB,change=c)
do('1408C3C40','String_1402A5050','''struct String_140035890;
struct View_140111C30;
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pView);   // 0x0000000140111C30
struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10  top bit: pData is the local buffer
    char aBuffer[0xA0];                         // 0x18

    String_1402A5050(const String_1402A5050& tOther) { sub_0000000140111C30(reinterpret_cast<String_140035890*>(this), reinterpret_cast<const View_140111C30*>(&tOther)); }
    String_1402A5050(String_1402A5050&& tOther);   // 0x00000001402A5050
};
''',RM,DR,umine='inline',change='1408B7C10')
