#include <memory>
#include <new>
void String_14025D300(void*,void*); // 0x000000014025D300
struct Prefix_1407C8F60{char a[0xB8];Prefix_1407C8F60(Prefix_1407C8F60& other){String_14025D300(this,&other);}};
struct Record_1407C8F60:Prefix_1407C8F60{int nB8,nBC,nC0;bool bC4,bC5,bC6;Record_1407C8F60(Record_1407C8F60& other):Prefix_1407C8F60(other),nB8(other.nB8),nBC(other.nBC),nC0(other.nC0),bC4(other.bC4),bC5(other.bC5),bC6(other.bC6){} };
// 0x00000001407C8F60
Record_1407C8F60* sub_00000001407C8F60(void* pUnused,Record_1407C8F60* pFirst,Record_1407C8F60* pLast,Record_1407C8F60* pOut){return std::uninitialized_copy(pFirst,pLast,pOut);}

