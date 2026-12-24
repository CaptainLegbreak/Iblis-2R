
// iblis: std:c++17
#include <memory>
#include <utility>
void String_14025D300(void*,void*); // 0x000000014025D300
struct Prefix_1407C8F60{char a[0xB8];Prefix_1407C8F60(Prefix_1407C8F60& other){String_14025D300(this,&other);}};
struct Handle_1407C8BA0{void* pObject;void* pControl;Handle_1407C8BA0(Handle_1407C8BA0&& other){pObject=other.pObject;pControl=other.pControl;other.pObject=nullptr;other.pControl=nullptr;}};
struct Record_1407C8BA0:Prefix_1407C8F60{Handle_1407C8BA0 value;Record_1407C8BA0(Record_1407C8BA0&& other):Prefix_1407C8F60(other),value(std::move(other.value)){} };
// 0x00000001407C8BA0
Record_1407C8BA0* sub_00000001407C8BA0(void* pUnused,Record_1407C8BA0* pFirst,Record_1407C8BA0* pLast,Record_1407C8BA0* pOut){return std::uninitialized_move(pFirst,pLast,pOut);}
