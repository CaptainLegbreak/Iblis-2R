struct SelectionWidget_1405EDCB0;struct SelectionVtbl_1405EDCB0{void* slots[12];void(*OnActivate)(SelectionWidget_1405EDCB0*);void(*OnDeactivate)(SelectionWidget_1405EDCB0*);void(*OnRelatedDeactivate)(SelectionWidget_1405EDCB0*);};
struct SelectionWidget_1405EDCB0{SelectionVtbl_1405EDCB0* pVtbl;};
struct SelectionGroup_1405EDCB0{bool bEnabled;SelectionWidget_1405EDCB0* pActive;SelectionWidget_1405EDCB0* pRelated;};
void sub_00000001405EDCB0(SelectionGroup_1405EDCB0*,SelectionWidget_1405EDCB0*,SelectionWidget_1405EDCB0*); // 0x00000001405EDCB0
// iblis: differs actual submitted65D670 definition proves SelectionGroup/SelectionWidget physical prefixes; older declarations Registry*,Widget*,void* use generic placeholder names for the same three pointers.
struct Child{void** vptr;char gap8[0x48];bool enabled;void Update(){reinterpret_cast<void(*)(Child*)>(vptr[6])(this);}};
struct Widget{void* vptr;char gap8[0x50];Child** children;unsigned long long count;char gap68[0xF8];SelectionWidget_1405EDCB0* related;};
SelectionWidget_1405EDCB0* sub_00000001405FEBE0(Widget*); // 0x00000001405FEBE0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140C81FE0(Widget*); // 0x0000000140C81FE0
struct Panel{char prefix[0x180];SelectionGroup_1405EDCB0 group;Widget* active;};struct UI{char prefix[0xD0];Panel* panel;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern char g_0000000141DCF25F; // 0x0000000141DCF25F
extern bool g_0000000141DEBB2C; // 0x0000000141DEBB2C
extern unsigned char g_0000000141DEBB2D; // 0x0000000141DEBB2D
// Inferred UI selection transition followed by enabled-child update; canonical group model copied from verified65D670.
// 0x0000000140C81260
void sub_0000000140C81260(Widget* self){if(g_0000000141DCF25F){g_0000000141DEBB2D=0;g_0000000141DEBB2C=false;auto panel=g_0000000141E076A8->panel;if(self){auto related=self->related;if(!related)related=sub_00000001405FEBE0(self);self->related=related;sub_00000001405EDCB0(&panel->group,reinterpret_cast<SelectionWidget_1405EDCB0*>(self),related);panel->active=self;}sub_0000000140C81FE0(self);}auto first=self->children;auto last=first+self->count;for(;first!=last;++first){auto child=*first;if(child->enabled)child->Update();}}

