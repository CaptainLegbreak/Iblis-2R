#include <memory>
#include <new>
void Payload_1402A5F00(void*,void*); // 0x00000001402A5050
struct Prefix_14083A120{char a[0xB8];Prefix_14083A120(Prefix_14083A120& other){Payload_1402A5F00(this,&other);}};
struct Record_14083A120:Prefix_14083A120{int nB8,nBC,nC0;bool bC4,bC5,bC6;Record_14083A120(Record_14083A120& other):Prefix_14083A120(other),nB8(other.nB8),nBC(other.nBC),nC0(other.nC0),bC4(other.bC4),bC5(other.bC5),bC6(other.bC6){} };
// 0x000000014083A120
Record_14083A120* sub_000000014083A120(void* pUnused,Record_14083A120* pFirst,Record_14083A120* pLast,Record_14083A120* pOut){return std::uninitialized_copy(pFirst,pLast,pOut);}

