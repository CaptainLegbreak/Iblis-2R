typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern const char g_00000001415F6C40[]; // 0x00000001415F6C40
extern const char g_0000000141726058[]; // 0x0000000141726058
struct Profile250B30 {char name[104];unsigned long long total;unsigned count,pad;};
extern Profile250B30 g_0000000141994E50[23]; // 0x0000000141994E50
void sub_00000001402C9820(int,int,int,unsigned,const char*,unsigned long long,const char*,...); // 0x00000001402C9820
// Actual ProfCore.cpp WriteProfileCounters loop, adapted to observed120-byte D2R records and unsigned format.
// 0x0000000140250B30
void sub_0000000140250B30(){auto frequency=g_0000000141D1CA38();sub_00000001402C9820(1,2,1,0x80000,g_00000001415F6C40,0,g_0000000141726058,frequency);for(int i=0;i<23;++i)sub_00000001402C9820(1,2,1,0x80000,g_00000001415F6C40,0,"FUNCTION: %30s, TIME %12u, COUNT %5u",g_0000000141994E50[i].name,(unsigned)g_0000000141994E50[i].total,g_0000000141994E50[i].count);}
