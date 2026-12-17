struct Widget {virtual void slot0()=0;virtual void slot1()=0;virtual void slot2()=0;virtual void slot3()=0;virtual void invoke(void*)=0;unsigned char reserved[72];bool active;Widget**begin;unsigned long long count;};
void sub_00000001406678E0(Widget*,void*); // 0x1406678E0
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x1400649B0
void sub_00000001401ED200(Widget*,void*); // 0x1401ED200
void sub_00000001401ED710(void*,void*,void*); // 0x1401ED710
extern void* g_0000000141EF6918; // 0x141EF6918
struct Event_1401EC8E0{unsigned long long group,type;};
// non-original: recovered event IDs expressed by full literal plus FNV first-character seed.
// 0x1401EC8E0
void sub_00000001401EC8E0(Widget*w,Event_1401EC8E0*e){if(e->group==sub_00000001400649B0("SystemMessage"+1,0xaf640e4c86024182ull)&&e->type==sub_00000001400649B0("RenderingToHDChanged"+1,0xaf640f4c86024335ull)){sub_00000001401ED710(g_0000000141EF6918,e,(char*)w+0x170);}else if(e->group==sub_00000001400649B0("InputMessage"+1,0xaf64044c86023084ull)){sub_00000001401ED200(w,e);return;}sub_00000001406678E0(w,e);}
