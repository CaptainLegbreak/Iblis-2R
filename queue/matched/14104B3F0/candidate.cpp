#include <algorithm>
void sub_000000014104B4A0(unsigned short*,unsigned); // 0x000000014104B4A0
void sub_000000014104B630(unsigned*,unsigned); // 0x000000014104B630
// Inferred indexed triangle winding dispatcher. Both branch destinations are independent surveyed entries, so the conditional branch is a tail call, not missing function extent.
// 0x000000014104B3F0
void sub_000000014104B3F0(void*data,unsigned count,unsigned stride,unsigned mode){switch(mode){case 0:{if(stride==2)sub_000000014104B4A0(static_cast<unsigned short*>(data),count);else sub_000000014104B630(static_cast<unsigned*>(data),count);return;}case 1:break;default:return;}if(!count)return;if(stride==2){auto p=static_cast<unsigned short*>(data);for(unsigned base=0;base<count;base+=3)std::swap(p[base+1],p[base+2]);}else{auto p=static_cast<unsigned*>(data);for(unsigned base=0;base<count;base+=3)std::swap(p[base+1],p[base+2]);}}

