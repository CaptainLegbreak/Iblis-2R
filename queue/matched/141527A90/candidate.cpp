// Atexit destructor: tears down two adjacent globals, written as a plain function.
struct List_1405DF770;
void sub_00000001405DF770(List_1405DF770* pThis);   // 0x00000001405DF770
void Member_14006EFD0(void* pObject);   // 0x0000000140077120
// iblis: differs the atexit destructor passes only the object; the other arguments are unused on this path
extern List_1405DF770 g_0000000141997360;   // 0x0000000141997360
extern unsigned long long g_0000000141997340;   // 0x0000000141997340

// 0x0000000141527A90
void sub_0000000141527A90()
{
    sub_00000001405DF770((List_1405DF770*)((char*)&g_0000000141997360));
    Member_14006EFD0((char*)&g_0000000141997340);
}
