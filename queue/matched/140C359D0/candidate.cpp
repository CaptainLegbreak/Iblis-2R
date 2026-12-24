// Sets flag 1, posts a hashed event to the global dispatcher, then hands the object on.
void sub_0000000140130EC0(int nValue, bool bFlag);   // 0x0000000140130EC0
struct Table_1670A0;
void sub_0000000140138BC0(Table_1670A0*p,unsigned long long key);   // 0x0000000140138BC0
void sub_00000001406060E0(void* pObject);   // 0x00000001406060E0
// iblis: differs this caller passes its object through rcx to the tail call; the no-argument declaration elsewhere ignores it
extern void* g_0000000141E076B0;   // 0x0000000141E076B0

// 0x0000000140C359D0
void sub_0000000140C359D0(void* pObject)
{
    sub_0000000140130EC0(1, true);
    sub_0000000140138BC0((Table_1670A0*)g_0000000141E076B0, 0xE05A46C897A3ADA6ULL);
    sub_00000001406060E0(pObject);
}
