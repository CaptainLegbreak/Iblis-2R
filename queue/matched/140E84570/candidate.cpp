// Non-original value view of the observed12-byte vector rows.
struct sub_0000000140F7F840_Row{int nValue,nUnused04,nUnused08;};
extern sub_0000000140F7F840_Row g_0000000141C37830[]; // 0x0000000141C37830
// Returns the signed component selected by one of six axis directions, or1 for an unknown direction.
// 0x0000000140E84570
int sub_0000000140E84570(int axis,int index){sub_0000000140F7F840_Row v=g_0000000141C37830[index];int result=1;switch(axis){case 0:return -v.nValue;case 1:return v.nValue;case 2:return -v.nUnused04;case 3:return v.nUnused04;case 4:return v.nUnused08;case 5:result=-v.nUnused08;break;default:break;}return result;}


