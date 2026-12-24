// Non-original minimal widget/controller prefixes; actual matched interface declarations retained at calls.
struct Widget{char p0[0x51];bool enabled;char p52[0x10e];void* context;char p168[0xe8];Widget* cached;};struct Owner_1405FED20;struct IObject_1405FED20;struct SelectionGroup_1405EDCB0;struct SelectionWidget_1405EDCB0;struct UI{char pad[0xd0];Owner_1405FED20* owner;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
void sub_00000001405FED20(Owner_1405FED20*,IObject_1405FED20*); // 0x00000001405FED20
struct Widget_1405FEBE0;
struct Screen_1405FEBE0;
Widget_1405FEBE0* sub_00000001405FEBE0(Screen_1405FEBE0* pThis);   // 0x00000001405FEBE0
void sub_00000001405EDCB0(SelectionGroup_1405EDCB0*,SelectionWidget_1405EDCB0*,SelectionWidget_1405EDCB0*); // 0x00000001405EDCB0
// iblis: differs actual submitted65D670 definition is SelectionGroup/SelectionWidget triple; older opaque declarations use Registry/Widget/void*.
void sub_00000001405ED370(void*,bool); // 0x00000001405ED370
// 0x00000001401D9560
void sub_00000001401D9560(Widget* widget){sub_00000001405FED20(g_0000000141E076A8->owner,(IObject_1405FED20*)widget);auto child=widget->cached;if(child){if(child->enabled){auto owner=g_0000000141E076A8->owner;auto context=child->context;if(!context)context=((void*)sub_00000001405FEBE0((Screen_1405FEBE0*)child));child->context=context;sub_00000001405EDCB0((SelectionGroup_1405EDCB0*)((char*)owner+0x180),(SelectionWidget_1405EDCB0*)child,(SelectionWidget_1405EDCB0*)context);*(Widget**)((char*)owner+0x198)=child;}widget->cached=nullptr;}sub_00000001405ED370(g_0000000141E076A8->owner,true);}
