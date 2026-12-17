#include <new>
#include <xmmintrin.h>
extern "C" int atexit(void(*)());
void sub_00000001415B9CD0(); // 0x00000001415B9CD0
struct String_1407CBBE0 {
 char bFlag;char* pData;unsigned long long nSize,nCapacity;char aBuffer[0x20];
 String_1407CBBE0(); // 0x00000001407CBBE0
};
struct Record_1407CA910 {String_1407CBBE0 tName;char pad40[0xE0];};
// non-original: floating zero view initializes the integer count to identical all-zero bits without a live integer zero across element constructors.
struct Buffer_1407CA910 {void* pData;union {unsigned long long nCount;double fZeroCount;};unsigned long long nCapacity;void* aBuffer[16];Buffer_1407CA910():pData(aBuffer),fZeroCount(0.0),nCapacity(0x8000000000000010ull){} };
// non-original: explicit sixteen-byte zero blocks preserve the observed tagged-payload initialization.
struct Payload_1407CA910 {union {unsigned long long nValue;float first[4];};float second[4];unsigned long long tail;
 Payload_1407CA910() {_mm_storeu_ps(first,_mm_setzero_ps());nValue=1;_mm_storeu_ps(second,_mm_setzero_ps());tail=0;}
};
struct State_1407CA910 {
 Buffer_1407CA910 tValues;Record_1407CA910 aRecords[4];Payload_1407CA910 tA,tB;unsigned short nFlags;
 State_1407CA910():nFlags(0) {atexit(sub_00000001415B9CD0);}
};
extern State_1407CA910 g_0000000142067F40; // 0x0000000142067F40
struct Init_1407CA910 {Init_1407CA910() {new(&g_0000000142067F40) State_1407CA910;}};
// Initializes the four-record global registry and its tagged payloads once.
// 0x00000001407CA910
State_1407CA910* sub_00000001407CA910() {static Init_1407CA910 s_Init;return &g_0000000142067F40;}
