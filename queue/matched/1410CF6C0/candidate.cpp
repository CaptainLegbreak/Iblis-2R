#include <algorithm>
void sub_00000001410CF770(unsigned short*,unsigned); // 0x00000001410CF770
void sub_00000001410CF900(unsigned*,unsigned); // 0x00000001410CF900
// Inferred indexed triangle winding dispatcher. Both branch destinations are independent surveyed entries, so the conditional branch is a tail call, not missing function extent.
// 0x00000001410CF6C0
void sub_00000001410CF6C0(void*data,unsigned count,unsigned stride,unsigned mode){switch(mode){case 0:{if(stride==2)sub_00000001410CF770(static_cast<unsigned short*>(data),count);else sub_00000001410CF900(static_cast<unsigned*>(data),count);return;}case 1:break;default:return;}if(!count)return;if(stride==2){auto p=static_cast<unsigned short*>(data);for(unsigned base=0;base<count;base+=3)std::swap(p[base+1],p[base+2]);}else{auto p=static_cast<unsigned*>(data);for(unsigned base=0;base<count;base+=3)std::swap(p[base+1],p[base+2]);}}

