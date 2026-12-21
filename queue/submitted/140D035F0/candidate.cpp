struct SelectionWidget_14065D670;struct SelectionVtbl_14065D670{void* slots[12];void(*OnActivate)(SelectionWidget_14065D670*);void(*OnDeactivate)(SelectionWidget_14065D670*);void(*OnRelatedDeactivate)(SelectionWidget_14065D670*);};
struct SelectionWidget_14065D670{SelectionVtbl_14065D670* pVtbl;};
struct SelectionGroup_14065D670{bool bEnabled;SelectionWidget_14065D670* pActive;SelectionWidget_14065D670* pRelated;};
void sub_000000014065D670(SelectionGroup_14065D670*,SelectionWidget_14065D670*,SelectionWidget_14065D670*); // 0x000000014065D670
// iblis: differs actual submitted65D670 definition proves SelectionGroup/SelectionWidget physical prefixes; older declarations Registry*,Widget*,void* use generic placeholder names for the same three pointers.
struct Child{void** vptr;char gap8[0x48];bool enabled;void Update(){reinterpret_cast<void(*)(Child*)>(vptr[6])(this);}};
struct Widget{void* vptr;char gap8[0x50];Child** children;unsigned long long count;char gap68[0xF8];SelectionWidget_14065D670* related;};
SelectionWidget_14065D670* sub_000000014066E520(Widget*); // 0x000000014066E520
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140D04370(Widget*); // 0x0000000140D04370
struct Panel{char prefix[0x180];SelectionGroup_14065D670 group;Widget* active;};struct UI{char prefix[0xD0];Panel* panel;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7
extern bool g_0000000141EDADCC; // 0x0000000141EDADCC
extern unsigned char g_0000000141EDADCD; // 0x0000000141EDADCD
// Inferred UI selection transition followed by enabled-child update; canonical group model copied from verified65D670.
// 0x0000000140D035F0
void sub_0000000140D035F0(Widget* self){if(g_0000000141EBE4B7){g_0000000141EDADCD=0;g_0000000141EDADCC=false;auto panel=g_0000000141EF6910->panel;if(self){auto related=self->related;if(!related)related=sub_000000014066E520(self);self->related=related;sub_000000014065D670(&panel->group,reinterpret_cast<SelectionWidget_14065D670*>(self),related);panel->active=self;}sub_0000000140D04370(self);}auto first=self->children;auto last=first+self->count;for(;first!=last;++first){auto child=*first;if(child->enabled)child->Update();}}

