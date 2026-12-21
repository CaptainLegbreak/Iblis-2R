struct UI{char prefix[0xB9];bool textEnabled;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590
extern void* g_0000000141EF6918; // 0x0000000141EF6918
extern int g_PlayerIndex; // 0x0000000141EBE5EC
struct SlotFlag_0000000141E12221{bool value;char unknown[15];};
extern SlotFlag_0000000141E12221 g_0000000141E12221[]; // 0x0000000141E12221
void sub_0000000140083310(); // 0x0000000140083310
void sub_00000001401073B0(int); // 0x00000001401073B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001401670A0(void*,unsigned long long); // 0x00000001401670A0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Screen_0000000140D07810;
void sub_0000000140D08A70(Screen_0000000140D07810*); // 0x0000000140D08A70
struct Child{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Update();char prefix8[0x48];bool active;};
struct Screen_0000000140D07810{char prefix[0x58];Child** data;unsigned long long count;};
inline bool TextEnabled(){auto ui=g_0000000141EF6910;if(ui)return ui->textEnabled;return g_0000000141EDE590>0.f;}
// 0x0000000140D078B0
void sub_0000000140D078B0(Screen_0000000140D07810* self){if(TextEnabled())sub_0000000140D08A70(self);sub_00000001401670A0(g_0000000141EF6918,0x92AD9BE696113006ull);sub_0000000140083310();unsigned index=static_cast<unsigned>(g_PlayerIndex);g_0000000141E12221[index].value=false;sub_00000001401073B0(index);auto first=self->data;auto last=first+self->count;while(first!=last){auto child=*first;if(child->active)child->Update();++first;}}
