#include <cstring>
struct Slice_1409A2380{unsigned long long handle;char* data;unsigned offset,size;};
struct Context_1409A2380;struct Node_1409A2380;
struct Owner_1409A2380{Context_1409A2380* context;Node_1409A2380* current;Slice_1409A2380 Allocate(unsigned,unsigned); // 0x00000001409A2380
};
extern Owner_1409A2380 g_0000000141D26C48; // 0x0000000141D26C48
extern int g_0000000141D27644; // 0x0000000141D27644
extern int g_0000000141DEF35C; // 0x0000000141DEF35C
extern float g_0000000141DEF340[8]; // 0x0000000141DEF340
struct Device;
struct DeviceVtbl{void* slots[73];void(*Upload)(Device*,unsigned,unsigned long long,unsigned,unsigned);};
struct Device{DeviceVtbl* pVtbl;};struct DeviceHolder{char prefix[0x20];Device device;};struct Renderer{void* prefix;DeviceHolder* holder;};
Renderer* sub_00000001404B1D20(); // 0x00000001404B1D20
inline bool CurrentEnabled(){return g_0000000141DEF35C!=0;}
// Inferred32B constant-buffer publication. Slice24 opaque member ABI is grounded by actual A14F90 complete output fields, not maximum caller stack space. Device slot248 explicit physical view.
// 0x00000001404B4470
void sub_00000001404B4470(bool enabled){if(CurrentEnabled()==enabled)return;if(enabled){int mode=g_0000000141D27644;g_0000000141DEF35C=1;if(static_cast<unsigned>(mode-1)>1)g_0000000141DEF35C=0;}else g_0000000141DEF35C=0;auto slice=g_0000000141D26C48.Allocate(32,256);auto destination=slice.data;std::memcpy(destination,g_0000000141DEF340,16);std::memcpy(destination+16,g_0000000141DEF340+4,16);auto renderer=sub_00000001404B1D20();auto device=&renderer->holder->device;device->pVtbl->Upload(device,1,slice.handle,slice.offset,slice.size);}


