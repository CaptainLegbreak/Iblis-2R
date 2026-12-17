#include <string.h>
using U64=unsigned long long;
struct IAllocator_415AEB00{virtual void Slot0();virtual void* Alloc(U64,U64);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator;struct AllocTable{void*slot0;void*(*allocate)(Allocator*,U64,U64);void*slot2;void*slot3;void(*free)(Allocator*,void*);};struct Allocator{AllocTable*table;};
// non-original actual allocator-slot physical view; canonical accessor retained.
struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
struct Info_D63A60{U64 size,alignment;bool canInline;};struct Callable_D63A60;
struct CallableTable_D63A60{void(*destroy)(Callable_D63A60*,unsigned);void*slot8;void(*info)(Callable_D63A60*,Info_D63A60*);void*slot18;void(*clone)(Callable_D63A60*,void*);};struct Callable_D63A60{CallableTable_D63A60*table;};
struct Storage_D63A60{U64 words[5];bool Assign(const Storage_D63A60*);Callable_D63A60*Get()const{return (*reinterpret_cast<const unsigned char*>(this)&1)?reinterpret_cast<Callable_D63A60*>(words[0]&~1ull):reinterpret_cast<Callable_D63A60*>(const_cast<Storage_D63A60*>(this));}};struct Owner_D63A60{char prefix[16];Storage_D63A60 callback;};
// non-original initial pointer-value memcmp boundary retains redundant cleanup checks; byte tag access and actual allocator virtual declaration preserve source phases.
// non-original tagged callable physical slot/value model; actual40B inline limit and info fields are observed.
inline bool Storage_D63A60::Assign(const Storage_D63A60*source){auto dest=this;auto current=dest->Get();Callable_D63A60*null=nullptr;if(memcmp(&current,&null,sizeof current)!=0)return false;if(source!=dest){auto old=dest->Get();if(old){old->table->destroy(old,0);sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(dest));}auto object=source->Get();if(object){Info_D63A60 info;object->table->info(object,&info);U64 size=info.size;void*memory;if(info.canInline&&size<=40&&info.alignment<=8)memory=dest;else{auto allocator=sub_0000000140BB4BD0();memory=allocator->Alloc(size,16);if(memory!=dest)dest->words[0]=reinterpret_cast<U64>(memory)|1;}object->table->clone(object,memory);}}return true;}

// 0x0000000140D63A60
bool sub_0000000140D63A60(Owner_D63A60*self,const Storage_D63A60*source){return self->callback.Assign(source);}
