// Sets flag 1, posts a hashed event to the global dispatcher, then hands the object on.
void sub_000000014015BEE0(int nValue, bool bFlag);   // 0x000000014015BEE0
struct Table_1670A0;
void sub_00000001401670A0(Table_1670A0*p,unsigned long long key);   // 0x00000001401670A0
void sub_0000000140675990(void* pObject);   // 0x0000000140675990
// iblis: differs this caller passes its object through rcx to the tail call; the no-argument declaration elsewhere ignores it
extern void* g_0000000141EF6918;   // 0x0000000141EF6918

// 0x0000000140CB2130
void sub_0000000140CB2130(void* pObject)
{
    sub_000000014015BEE0(1, true);
    sub_00000001401670A0((Table_1670A0*)g_0000000141EF6918, 0xE05A46C897A3ADA6ULL);
    sub_0000000140675990(pObject);
}
