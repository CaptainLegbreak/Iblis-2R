struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct WidgetAllocator_14021CD70:IAllocator_415AEB00{};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_00000001417220C0[]; // 0x00000001417220C0
void sub_0000000140663DD0(char*); // 0x0000000140663DD0
// iblis: differs This observed member cleanup call sets only RCX to member628; extra formals in other callers are not established inputs here, so this call-site view retains only the observed member parameter. Full callee source is unknown.
struct Object_1401DACA0;
void sub_00000001401DACA0(Object_1401DACA0*); // 0x00000001401DACA0
void sub_000000014005F410(void*,unsigned long long); // 0x000000014005F410
// iblis: differs observed sized delete passes pointer RCX,size640 EDX; old empty autogen void() omits parameters.
struct Object_14021CD70{const void* vtable;char unknown[0x5F0];void* data;unsigned long long size;long long capacity;char gap[0x18];char member[0x18];};
// Inferred deleting widget destructor: member628, buffer5F8 then verified base.
// 0x000000014021CD70
Object_14021CD70* sub_000000014021CD70(Object_14021CD70* self,unsigned flags){self->vtable=g_00000001417220C0;sub_0000000140663DD0(self->member);if(self->capacity>=0){auto data=self->data;sub_0000000140BB4BD0()->Free(data);}sub_00000001401DACA0((Object_1401DACA0*)self);if(flags&1){if(!(flags&4)){((WidgetAllocator_14021CD70*)((char*)&g_0000000141A87F18))->Free(self);return self;}sub_000000014005F410(self,0x640);}return self;}

