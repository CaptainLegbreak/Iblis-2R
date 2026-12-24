
struct D2FileTimeStrc{unsigned int dwLowDateTime,dwHighDateTime;};
union D2LargeTimeStrc{struct{unsigned int dwLow,dwHigh;};unsigned long long qwValue;};
typedef void(*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868; // 0x0000000141C2D868
// FILETIME epoch conversion shared with verified C02EE0/7D1A70, inlined here.
inline int NowMilliseconds_141310780(){D2FileTimeStrc ft;g_0000000141C2D868(&ft);D2LargeTimeStrc time;time.dwHigh=ft.dwHighDateTime;time.dwLow=ft.dwLowDateTime;unsigned long long nanos=(time.qwValue-0x19DB1DED53E8000ULL)*100;return static_cast<int>(static_cast<long long>(nanos)/1000000);}
struct String_141310780{char* pData;unsigned long long nSize,nCapacity;char aInline[16];String_141310780(){nSize=0;pData=aInline;nCapacity=0x800000000000000FULL;pData[0]=0;}};
struct Object_141310780{int n0;char unknown4[4];String_141310780 text;int n30;short n34;char unknown36[2];int n38,nTimestamp,n40;char unknown44[4];void* p48;void* p50;Object_141310780();};
// 0x0000000141310780
Object_141310780::Object_141310780():n0(0),n30(0),n34(0),n38(0),nTimestamp(NowMilliseconds_141310780()),n40(0),p48(nullptr),p50(nullptr){}
