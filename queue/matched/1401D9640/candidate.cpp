struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct WidgetAllocator_1401D9640:IAllocator_415AEB00{};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_0000000141635E70[]; // 0x0000000141635E70
void sub_00000001405F4490(char*); // 0x00000001405F4490
// iblis: differs This observed member cleanup call sets only RCX to member628; extra formals in other callers are not established inputs here, so this call-site view retains only the observed member parameter. Full callee source is unknown.
struct Object_140198230;
void sub_0000000140198230(Object_140198230*); // 0x0000000140198230
void sub_0000000140063C80(void*,unsigned long long); // 0x0000000140063C80
// iblis: differs observed sized delete passes pointer RCX,size640 EDX; old empty autogen void() omits parameters.
struct Object_1401D9640{const void* vtable;char unknown[0x5F0];void* data;unsigned long long size;long long capacity;char gap[0x18];char member[0x18];};
// Inferred deleting widget destructor: member628, buffer5F8 then verified base.
// 0x00000001401D9640
Object_1401D9640* sub_00000001401D9640(Object_1401D9640* self,unsigned flags){self->vtable=g_0000000141635E70;sub_00000001405F4490(self->member);if(self->capacity>=0){auto data=self->data;sub_0000000140B3AC60()->Free(data);}sub_0000000140198230((Object_140198230*)self);if(flags&1){if(!(flags&4)){((WidgetAllocator_1401D9640*)((char*)&g_0000000141998D18))->Free(self);return self;}sub_0000000140063C80(self,0x640);}return self;}

