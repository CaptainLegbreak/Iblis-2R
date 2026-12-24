#include <intrin.h>
#include <new>
struct Item{void*prefix;long volatile refs;char gapC[0x20];long volatile registrations;};
struct Array{union{unsigned raw;struct{unsigned size:31,heap:1;};};unsigned pad;union{struct{Item**data;unsigned capacity;};Item*local[2];};};
bool sub_0000000140E863B0(Array*,unsigned); // 0x0000000140E863B0
struct Owner{char prefix[0x30];Array array;};
struct Ref{Item*item;static void* operator new(unsigned long long,void*where) noexcept{return where;}Ref(Item*p):item(p){if(p)_InterlockedIncrement(&p->refs);}};
inline Item** Data(Array*self){return self->heap?self->data:reinterpret_cast<Item**>((reinterpret_cast<unsigned long long>(self)+15)&~7ull);}

inline void Append(Array*self,Item*item){unsigned capacity=2;unsigned flags=self->raw;unsigned size=flags&0x7FFFFFFFu;unsigned char heap=flags>>31;if(heap)capacity=self->capacity;if(size>=capacity){unsigned needed=size+1;if(needed>2||heap){unsigned grown=needed+8+(needed>>1);if(grown<needed||!sub_0000000140E863B0(self,grown))return;}}self->raw=(self->raw&0x80000000u)|(size+1);new(Data(self)+size)Ref(item);}
// non-original: class-specific nullable placement allocation retains actual slot guard; raw header read/write represents same31-bit size and heap flag.
// Inferred31-bit counted two-inline-pointer array; explicit generic8-byte data alignment and actual reference constructor preserve native contracts.
// 0x0000000140E85D80
void sub_0000000140E85D80(Item*self,Owner*owner){if(owner){_InterlockedIncrement(&self->registrations);Append(&owner->array,self);}}





