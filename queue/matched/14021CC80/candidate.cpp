// Non-original minimal widget/controller prefixes; actual matched interface declarations retained at calls.
struct Widget{char p0[0x51];bool enabled;char p52[0x10e];void* context;char p168[0xe8];Widget* cached;};struct Owner_14065D120;struct IObject_14065D120;struct SelectionGroup_14065D670;struct SelectionWidget_14065D670;struct UI{char pad[0xd0];Owner_14065D120* owner;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
void sub_000000014065D120(Owner_14065D120*,IObject_14065D120*); // 0x000000014065D120
struct Widget_14066E520;
struct Screen_14066E520;
Widget_14066E520* sub_000000014066E520(Screen_14066E520* pThis);   // 0x000000014066E520
void sub_000000014065D670(SelectionGroup_14065D670*,SelectionWidget_14065D670*,SelectionWidget_14065D670*); // 0x000000014065D670
// iblis: differs actual submitted65D670 definition is SelectionGroup/SelectionWidget triple; older opaque declarations use Registry/Widget/void*.
void sub_000000014065CCD0(void*,bool); // 0x000000014065CCD0
// 0x000000014021CC80
void sub_000000014021CC80(Widget* widget){sub_000000014065D120(g_0000000141EF6910->owner,(IObject_14065D120*)widget);auto child=widget->cached;if(child){if(child->enabled){auto owner=g_0000000141EF6910->owner;auto context=child->context;if(!context)context=((void*)sub_000000014066E520((Screen_14066E520*)child));child->context=context;sub_000000014065D670((SelectionGroup_14065D670*)((char*)owner+0x180),(SelectionWidget_14065D670*)child,(SelectionWidget_14065D670*)context);*(Widget**)((char*)owner+0x198)=child;}widget->cached=nullptr;}sub_000000014065CCD0(g_0000000141EF6910->owner,true);}
