extern void* g_00000001419018F8; // 0x00000001419018F8
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
// Observed index-to-id switch; target table checked through the guarded original-image profile.
// 0x000000014006ECD0
void* sub_000000014006ECD0(int kind)
{
 switch(kind){
 case 0:return sub_0000000140477C70(0xFAB, g_00000001419018F8);
 case 1:return sub_0000000140477C70(0xFAA, g_00000001419018F8);
 case 2:return sub_0000000140477C70(0xFA9, g_00000001419018F8);
 case 3:return sub_0000000140477C70(0xFA8, g_00000001419018F8);
 case 4:return sub_0000000140477C70(0xFA7, g_00000001419018F8);
 case 5:return sub_0000000140477C70(0x2771, g_00000001419018F8);
 case 6:return sub_0000000140477C70(0x2772, g_00000001419018F8);
 case 7:return sub_0000000140477C70(0x6BAF, g_00000001419018F8);
 default:return nullptr;
 }
}

