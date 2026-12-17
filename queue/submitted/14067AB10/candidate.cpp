
struct Entry_14067AB10{char data[0x2E8];};
struct Object_14067AB10{char unknown0[0x168];Entry_14067AB10* pData;unsigned long long nCount;char unknown178[0xA39-0x178];bool bSameStart;};
void sub_0000000140679FA0(Object_14067AB10*,Entry_14067AB10*,Entry_14067AB10*,Entry_14067AB10*,bool); // 0x0000000140679FA0
// 0x000000014067AB10
void sub_000000014067AB10(Object_14067AB10* p){if(p->nCount){auto first=p->pData;for(int i=1;static_cast<unsigned long long>(i)<p->nCount;++i)sub_0000000140679FA0(p,first,p->bSameStart?first:p->pData+(i-1),p->pData+i,false);}}
