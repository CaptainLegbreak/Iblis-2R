struct D2FileTimeStrc{unsigned long dwLowDateTime,dwHighDateTime;};
union ULARGE_INTEGER{struct{unsigned long LowPart,HighPart;};unsigned long long QuadPart;};
typedef void(*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40; // 0x0000000141D1CA40
extern unsigned int g_0000000141EBDAF0[624]; // 0x0000000141EBDAF0
extern unsigned int g_0000000141EBE4B0; // 0x0000000141EBE4B0
// Inferred time-based engine MT19937 seed initialization; timestamp assembled from FILETIME words.
// 0x000000014005C210
void sub_000000014005C210(){D2FileTimeStrc ft;g_0000000141D1CA40(&ft);ULARGE_INTEGER stamp;stamp.HighPart=ft.dwHighDateTime;stamp.LowPart=ft.dwLowDateTime;long long nanos=(long long)(stamp.QuadPart*100ull+0x5e6684f4b3960000ull);unsigned int seed=(unsigned)(nanos/1000000ll);if(!seed)seed=1;g_0000000141EBDAF0[0]=seed;for(unsigned long long i=1;i<624;++i){unsigned value=g_0000000141EBDAF0[i-1];g_0000000141EBDAF0[i]=1812433253u*(value^(value>>30))+(unsigned)i;}g_0000000141EBE4B0=624;}

