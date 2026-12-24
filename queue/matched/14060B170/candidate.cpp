
struct Entry_14060B170{char data[0x2E8];};
struct Object_14060B170{char unknown0[0x168];Entry_14060B170* pData;unsigned long long nCount;char unknown178[0xA39-0x178];bool bSameStart;};
void sub_000000014060A600(Object_14060B170*,Entry_14060B170*,Entry_14060B170*,Entry_14060B170*,bool); // 0x000000014060A600
// 0x000000014060B170
void sub_000000014060B170(Object_14060B170* p){if(p->nCount){auto first=p->pData;for(int i=1;static_cast<unsigned long long>(i)<p->nCount;++i)sub_000000014060A600(p,first,p->bSameStart?first:p->pData+(i-1),p->pData+i,false);}}
