// Non-original pointer-bearing union view models the observed cookie-free date payload; original wrapper type is unresolved.
struct D2LogDateStrc{union{struct{int nUnused,nSecond,nMinute,nHour,nDay,nMonth,nYear,nWeekDay,nYearDay,nDST;};void* opaque;};};
int sub_00000001400A3C50(const char*,const char*,...); // 0x00000001400A3C50
struct DateTime_140BC86A0;
long long sub_0000000140BC86A0(const DateTime_140BC86A0* pTime);   // 0x0000000140BC86A0
struct Text2C29F0{const char* data;};
// Parse a wall-clock timestamp and return its signed whole seconds.
// 0x00000001402C29F0
long long sub_00000001402C29F0(Text2C29F0* text){unsigned year=0,month=0,day=0,hour=0,minute=0,second=0;if(sub_00000001400A3C50(text->data,"%04u-%02u-%02u %02u:%02u:%02u",&year,&month,&day,&hour,&minute,&second)!=6)return 0;D2LogDateStrc date;date.nYear=year-1900;date.nWeekDay=0;date.nYearDay=0;date.nUnused=0;date.nMonth=month-1;date.nDay=day;date.nHour=hour;date.nMinute=minute;date.nSecond=second;date.nDST=0;return(long long)sub_0000000140BC86A0((const DateTime_140BC86A0*)&date)/1000000000LL;}

