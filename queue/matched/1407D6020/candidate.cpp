// iblis: std:c++17
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Array_140208280{void* data;unsigned long long size;long long capacity;};
void Assign(Array_140208280* pThis, Array_140208280* pOther);   // 0x0000000140208280
void sub_00000001407D62D0(void*); // 0x00000001407D62D0
struct Array_1407D6370;
void sub_00000001407D6370(Array_1407D6370* pThis, Array_1407D6370* pOther);   // 0x00000001407D6370
struct Second{char byte;Second& operator=(const Second& source){if(this!=&source){sub_00000001407D62D0(this);sub_00000001407D6370((Array_1407D6370*)this, (Array_1407D6370*)&source);}return *this;}};
struct Value{unsigned id;unsigned gap;bool enabled;char gap9[7];Array_140208280 first;Second second;};
inline void AssignSecond(void* to,const void* from){if(to!=from){sub_00000001407D62D0(to);sub_00000001407D6370((Array_1407D6370*)to, (Array_1407D6370*)from);}}
// Inferred memberwise assignment; exact nested storage identities not recovered.
// 0x00000001407D6020
Value* sub_00000001407D6020(Value* self,const Value* source){self->id=source->id;auto from=&source->first;auto to=&self->first;self->enabled=source->enabled;if(to!=(&source->first)){if(to->capacity>=0){auto data=to->data;sub_0000000140B3AC60()->Free(data);to->data=nullptr;}Assign(to, const_cast<Array_140208280*>(from));}self->second=source->second;return self;}



