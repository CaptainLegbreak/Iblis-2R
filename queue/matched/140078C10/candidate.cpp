extern void* g_00000001419F0968; // 0x00000001419F0968
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
// Observed index-to-id switch; target table checked through the guarded original-image profile.
// 0x0000000140078C10
void* sub_0000000140078C10(int kind)
{
 switch(kind){
 case 0:return sub_00000001404C3B50(0xFAB, g_00000001419F0968);
 case 1:return sub_00000001404C3B50(0xFAA, g_00000001419F0968);
 case 2:return sub_00000001404C3B50(0xFA9, g_00000001419F0968);
 case 3:return sub_00000001404C3B50(0xFA8, g_00000001419F0968);
 case 4:return sub_00000001404C3B50(0xFA7, g_00000001419F0968);
 case 5:return sub_00000001404C3B50(0x2771, g_00000001419F0968);
 case 6:return sub_00000001404C3B50(0x2772, g_00000001419F0968);
 case 7:return sub_00000001404C3B50(0x6BAF, g_00000001419F0968);
 default:return nullptr;
 }
}

