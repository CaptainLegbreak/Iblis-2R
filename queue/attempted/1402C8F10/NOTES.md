
## 2r-lanes0709-esk (esk), 2026-12-16 21:07:25

177B13diff solely initial context-type load hoisted before saved/state stores; original loads type after them. All switches/calls,manager increments,flags,frame exact otherwise. Context field offsets8,18,30,34,50,74,90. Initial manager throughowner+1C8. Reset helper returningtype and FirstDispatch wrapper inert; switchsource retained. Unknown original Context accessor/constructor style needed; no volatile/fake dependency used.

```cpp
struct Context;
struct Manager {char pad0[8];unsigned count;char padc[0x118];unsigned char generation;};
struct Owner {char pad[0x1c8];Manager* manager;};
struct Context {char pad0[8];int value;char padc[0xc];void* current;char pad20[0x10];int saved;int state;char pad38[0x18];unsigned flags;char pad54[0x20];int type;char pad78[0x18];Owner* owner;};
void sub_00000001402CA3E0(unsigned char,Context*); // 0x00000001402CA3E0
void sub_00000001402E9A50(Context*); // 0x00000001402E9A50
void sub_0000000140300B90(unsigned char,Context*); // 0x0000000140300B90
void sub_00000001402E9CF0(unsigned char,Context*); // 0x00000001402E9CF0
void sub_0000000140301230(unsigned char,Context*); // 0x0000000140301230
void sub_0000000140258E00(Manager*,Context*); // 0x0000000140258E00
inline int Reset(Context* context) {context->saved=context->value;context->state=666;return context->type;}
// 0x00000001402C8F10
void sub_00000001402C8F10(unsigned char version,Context* context) {
 auto manager=context->owner->manager;
 if(!context->current)sub_00000001402CA3E0(version,context);
 int type=Reset(context);
 switch(type) {case 1:sub_0000000140300B90(version,context);break;case 2:sub_00000001402E9A50(context);break;}
 switch(context->type) {case 1:sub_0000000140301230(version,context);break;case 2:sub_00000001402E9CF0(version,context);break;}
 context->flags|=0x100000;
 sub_0000000140258E00(manager,context);
 ++manager->generation;++manager->count;
}

```
