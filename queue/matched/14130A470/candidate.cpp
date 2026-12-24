// Win64 FileTimeToSystemTime ABI declarations; words follow the documented SYSTEMTIME order.
struct SystemTime_13992D0{unsigned short year,month,weekday,day,hour,minute,second,millisecond;};
extern "C" __declspec(dllimport) int __stdcall FileTimeToSystemTime(const unsigned long long*,SystemTime_13992D0*);
struct Calendar_13992D0{int year,month,day,hour,minute,second,microsecond,weekday;};
// Converts engine microseconds since Unix epoch to calendar fields.
// 0x000000014130A470
void sub_000000014130A470(const unsigned long long* time,Calendar_13992D0* result){unsigned long long filetime=(*time+11644473600000000ull)*10;SystemTime_13992D0 system{};FileTimeToSystemTime(&filetime,&system);result->year=system.year;result->month=system.month;result->day=system.day;result->weekday=system.weekday;result->hour=system.hour;result->minute=system.minute;result->second=system.second;result->microsecond=system.millisecond*1000;}
