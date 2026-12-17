#include <new>
// Storm TSLink invariant follows matched239E30; non-original node firstDWORD and arrayprefix views follow native accesses.
struct TSLink{TSLink* m_prevlink;void* m_next;TSLink():m_prevlink(nullptr),m_next(nullptr){}};struct Element{unsigned id;unsigned unused;TSLink link;Element():id(0xdddddddd){link.m_prevlink=&link;link.m_next=(void*)((unsigned long long)&link|1);}};struct ListNode;struct Array{unsigned size;unsigned pad;Element* data;unsigned capacity;void Resize(unsigned);};
void sub_000000014023A5D0(Array*,unsigned); // 0x000000014023A5D0
void sub_0000000140239E30(ListNode*); // 0x0000000140239E30
// 0x000000014023AE30
void Array::Resize(unsigned size){auto array=this;if(size>array->size){if(size>array->capacity){unsigned grown=(unsigned)((float)array->capacity*1.6f);sub_000000014023A5D0(array,size>grown?size:grown);}if(array->size<size){unsigned long long remaining=size-array->size;unsigned long long offset=(unsigned long long)array->size*sizeof(Element);do{new((char*)array->data+offset)Element();offset+=sizeof(Element);}while(--remaining);array->size=size;return;}}else if(size<array->size){for(unsigned i=size;i<array->size;++i)sub_0000000140239E30((ListNode*)(array->data+i));}array->size=size;}
