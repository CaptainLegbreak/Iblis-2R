#include <cstring>
struct Slice_140A14F90{unsigned long long handle;char* data;unsigned offset,size;};
struct Context_140A14F90;struct Node_140A14F90;
struct Owner_140A14F90{Context_140A14F90* context;Node_140A14F90* current;Slice_140A14F90 Allocate(unsigned,unsigned); // 0x0000000140A14F90
};
extern Owner_140A14F90 g_0000000141E15EC8; // 0x0000000141E15EC8
extern int g_0000000141E168C4; // 0x0000000141E168C4
extern int g_0000000141EDE5C4; // 0x0000000141EDE5C4
extern float g_0000000141EDE5A8[8]; // 0x0000000141EDE5A8
struct Device;
struct DeviceVtbl{void* slots[73];void(*Upload)(Device*,unsigned,unsigned long long,unsigned,unsigned);};
struct Device{DeviceVtbl* pVtbl;};struct DeviceHolder{char prefix[0x20];Device device;};struct Renderer{void* prefix;DeviceHolder* holder;};
Renderer* sub_0000000140520050(); // 0x0000000140520050
inline bool CurrentEnabled(){return g_0000000141EDE5C4!=0;}
// Inferred32B constant-buffer publication. Slice24 opaque member ABI is grounded by actual A14F90 complete output fields, not maximum caller stack space. Device slot248 explicit physical view.
// 0x0000000140522D40
void sub_0000000140522D40(bool enabled){if(CurrentEnabled()==enabled)return;if(enabled){int mode=g_0000000141E168C4;g_0000000141EDE5C4=1;if(static_cast<unsigned>(mode-1)>1)g_0000000141EDE5C4=0;}else g_0000000141EDE5C4=0;auto slice=g_0000000141E15EC8.Allocate(32,256);auto destination=slice.data;std::memcpy(destination,g_0000000141EDE5A8,16);std::memcpy(destination+16,g_0000000141EDE5A8+4,16);auto renderer=sub_0000000140520050();auto device=&renderer->holder->device;device->pVtbl->Upload(device,1,slice.handle,slice.offset,slice.size);}


