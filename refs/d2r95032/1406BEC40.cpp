unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x1400649B0
struct Event_1406BEC40;struct Widget_1406BEC40{void sub_00000001406BEC40(Event_1406BEC40*);};
void sub_00000001406BECE0(Widget_1406BEC40*,Event_1406BEC40*); // 0x1406BECE0
bool sub_00000001406BF020(Widget_1406BEC40*); // 0x1406BF020
void OnEventBase(Widget_1406BEC40*,void*); // 0x1406AFBA0
// iblis: differs the callee's own view passes nothing on; this caller hands over the widget and the event
struct UI
{
    char pad0[0xB8];
    bool pending;                           // 0xB8
};
extern UI*g_0000000141EF6910; // 0x141EF6910
struct Event_1406BEC40{unsigned long long group,type;};
// non-original: inferred event dispatcher view and unresolved category IDs.
// 0x1406BEC40
void Widget_1406BEC40::sub_00000001406BEC40(Event_1406BEC40*e){auto w=this;auto category=e->group;if(category!=0x4ae067c6248b6042ull){if(category==0x8d306b3049947355ull){sub_00000001406BECE0(w,e);return;}}else if(e->type==sub_00000001400649B0("RightMouseButtonDown"+1,0xaf640f4c86024335ull)&&sub_00000001406BF020(w)){if(g_0000000141EF6910)g_0000000141EF6910->pending=true;return;}OnEventBase(w,e);}

