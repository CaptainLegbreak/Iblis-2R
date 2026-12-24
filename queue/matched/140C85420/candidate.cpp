struct UI{char prefix[0xB9];bool textEnabled;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328
extern void* g_0000000141E076B0; // 0x0000000141E076B0
extern int g_PlayerIndex; // 0x0000000141DD2314
struct SlotFlag_0000000141D22FE1{bool value;char unknown[15];};
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[]; // 0x0000000141D22FE1
void sub_0000000140076810(); // 0x0000000140076810
void sub_00000001400E98D0(int); // 0x00000001400E98D0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140138BC0(void*,unsigned long long); // 0x0000000140138BC0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Screen_0000000140C85380;
void sub_0000000140C865E0(Screen_0000000140C85380*); // 0x0000000140C865E0
struct Child{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Update();char prefix8[0x48];bool active;};
struct Screen_0000000140C85380{char prefix[0x58];Child** data;unsigned long long count;};
inline bool TextEnabled(){auto ui=g_0000000141E076A8;if(ui)return ui->textEnabled;return g_0000000141DEF328>0.f;}
// 0x0000000140C85420
void sub_0000000140C85420(Screen_0000000140C85380* self){if(TextEnabled())sub_0000000140C865E0(self);sub_0000000140138BC0(g_0000000141E076B0,0x92AD9BE696113006ull);sub_0000000140076810();unsigned index=static_cast<unsigned>(g_PlayerIndex);g_0000000141D22FE1[index].value=false;sub_00000001400E98D0(index);auto first=self->data;auto last=first+self->count;while(first!=last){auto child=*first;if(child->active)child->Update();++first;}}
