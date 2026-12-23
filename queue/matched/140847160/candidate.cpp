// iblis: std:c++17
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Array_14024D5D0{void* data;unsigned long long size;long long capacity;};
void Assign(Array_14024D5D0* pThis, Array_14024D5D0* pOther);   // 0x000000014024D5D0
void sub_0000000140847410(void*); // 0x0000000140847410
struct Array_1408474B0;
void sub_00000001408474B0(Array_1408474B0* pThis, Array_1408474B0* pOther);   // 0x00000001408474B0
struct Second{char byte;Second& operator=(const Second& source){if(this!=&source){sub_0000000140847410(this);sub_00000001408474B0((Array_1408474B0*)this, (Array_1408474B0*)&source);}return *this;}};
struct Value{unsigned id;unsigned gap;bool enabled;char gap9[7];Array_14024D5D0 first;Second second;};
inline void AssignSecond(void* to,const void* from){if(to!=from){sub_0000000140847410(to);sub_00000001408474B0((Array_1408474B0*)to, (Array_1408474B0*)from);}}
// Inferred memberwise assignment; exact nested storage identities not recovered.
// 0x0000000140847160
Value* sub_0000000140847160(Value* self,const Value* source){self->id=source->id;auto from=&source->first;auto to=&self->first;self->enabled=source->enabled;if(to!=(&source->first)){if(to->capacity>=0){auto data=to->data;sub_0000000140BB4BD0()->Free(data);to->data=nullptr;}Assign(to, const_cast<Array_14024D5D0*>(from));}self->second=source->second;return self;}



