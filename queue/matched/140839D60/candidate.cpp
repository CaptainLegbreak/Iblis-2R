
// iblis: std:c++17
#include <memory>
#include <utility>
void Payload_1402A5F00(void*,void*); // 0x00000001402A5050
struct Prefix_14083A120{char a[0xB8];Prefix_14083A120(Prefix_14083A120& other){Payload_1402A5F00(this,&other);}};
struct Handle_140839D60{void* pObject;void* pControl;Handle_140839D60(Handle_140839D60&& other){pObject=other.pObject;pControl=other.pControl;other.pObject=nullptr;other.pControl=nullptr;}};
struct Record_140839D60:Prefix_14083A120{Handle_140839D60 value;Record_140839D60(Record_140839D60&& other):Prefix_14083A120(other),value(std::move(other.value)){} };
// 0x0000000140839D60
Record_140839D60* sub_0000000140839D60(void* pUnused,Record_140839D60* pFirst,Record_140839D60* pLast,Record_140839D60* pOut){return std::uninitialized_move(pFirst,pLast,pOut);}
