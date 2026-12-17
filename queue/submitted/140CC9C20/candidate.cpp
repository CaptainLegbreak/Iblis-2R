struct Type{void*unknown[2];Type*parent;};
struct Widget{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Slot7();virtual void Slot8();virtual void Slot9();virtual void Slot10();virtual Type*GetType();char gap8[0x55C-8];unsigned char index;char gap55D[0xA88-0x55D];unsigned char checked;};
Widget* UI_FindDescendantByName(Widget*,const char*); // 0x0000000140667600
Type* sub_000000014067B4F0(); // 0x000000014067B4F0
// iblis: differs actual noarg RAX type-token result compared by this native RTTI chain; older void passthrough ignores return.
Widget* sub_00000001406AEDB0(void*); // 0x00000001406AEDB0
struct Rule{unsigned char enabled;char unknown[0x107];};struct Rules{Rule*data;unsigned long long count;};struct Owner{char unknown[0x170];Rules*rules;char gap178[0x18];void*context;};
// Inferred UI rule toggle propagation, original class identities unknown.
// 0x0000000140CC9C20
void sub_0000000140CC9C20(Owner*self){auto root=sub_00000001406AEDB0(self->context);if(root){auto child=UI_FindDescendantByName(root,"EnableRuleToggle");if(child){auto expected=sub_000000014067B4F0();for(auto type=child->GetType();type;type=type->parent){if(type==expected){auto rules=self->rules;/* Non-original selected read-only toggle snapshot preserves the observed read before rule availability checks. */auto checked=*static_cast<volatile unsigned char*>(&child->checked);if(rules){auto index=root->index;if(index<rules->count)rules->data[index].enabled=checked;}return;}}}}}

