// 0x00000001405805F0  loads an object when the setting allows it (switching the effect off first), then hands it to one of two loaders
#include <cstring>
struct Slice_1409A2380{unsigned long long handle;char* data;unsigned offset,size;};
struct Context_1409A2380;struct Node_1409A2380;
struct Owner_1409A2380{Context_1409A2380* context;Node_1409A2380* current;
};
// The last argument is never read, so the link dropped it and its value is not known; the 0 stands for it.
Slice_1409A2380* Allocate(Owner_1409A2380* pThis,Slice_1409A2380* pSlice,unsigned size,unsigned alignment,unsigned nUnused); // 0x00000001409A2380
// iblis: differs written as a free function with the result's address, the only form in which the matcher can count the dropped argument of a member that returns a struct

extern Owner_1409A2380 g_0000000141D26C48; // 0x0000000141D26C48
extern int g_0000000141D27644; // 0x0000000141D27644
extern int g_0000000141DEF35C; // 0x0000000141DEF35C
extern float g_0000000141DEF340[8]; // 0x0000000141DEF340
struct Device;
struct DeviceVtbl{void* slots[73];void(*Upload)(Device*,unsigned,unsigned long long,unsigned,unsigned);};
struct Device{DeviceVtbl* pVtbl;};struct DeviceHolder{char prefix[0x20];Device device;};struct Renderer{void* prefix;DeviceHolder* holder;};
Renderer* sub_00000001404B1D20(); // 0x00000001404B1D20
inline bool CurrentEnabled(){return g_0000000141DEF35C!=0;}
// The verified 0x1404B4470, inlined here.
inline void SetEnabled_1404B4470(bool enabled){if(CurrentEnabled()==enabled)return;if(enabled){int mode=g_0000000141D27644;g_0000000141DEF35C=1;if(static_cast<unsigned>(mode-1)>1)g_0000000141DEF35C=0;}else g_0000000141DEF35C=0;Slice_1409A2380 slice;Allocate(&g_0000000141D26C48,&slice,32,256,0);auto destination=slice.data;std::memcpy(destination,g_0000000141DEF340,16);std::memcpy(destination+16,g_0000000141DEF340+4,16);auto renderer=sub_00000001404B1D20();auto device=&renderer->holder->device;device->pVtbl->Upload(device,1,slice.handle,slice.offset,slice.size);}

extern float g_0000000141DEF328;   // 0x0000000141DEF328

struct Object_140C24980;
int sub_0000000140C24980(Object_140C24980* pObject, int bLater);   // 0x0000000140C24980

struct Flags_140580780
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
    char pad08[0x0C];
    int n14;                                // 0x14
};
extern Flags_140580780* g_0000000141C814B8;   // 0x0000000141C814B8

struct Loader_140580780;
extern Loader_140580780 g_0000000141D26BC0;   // 0x0000000141D26BC0
int sub_0000000140580B80(Loader_140580780* pLoader, Object_140C24980* pObject, int nA, int nB, void* pC, unsigned char bE, int nD);   // 0x0000000140580B80
int sub_00000001405808A0(Loader_140580780* pLoader, Object_140C24980* pObject, int nA, int nB, void* pC, unsigned char bE, int nD);   // 0x00000001405808A0
// The fifth argument of both callees is one that neither reads and the original does not set; its value is not known, so nullptr is passed.
// Draws an object of the old interface, half see-through when the flag says so.
// 0x0000000140581800
int sub_0000000140581800(Object_140C24980* pObject, int nA, int nB, void* pC, int nD)
{
    int nResult = 0;
    if (sub_0000000140C24980(pObject, 1.0f > g_0000000141DEF328))
    {
        const unsigned char nAlpha = g_0000000141C814B8->n14 ? 0xC0 : 0xFF;
        SetEnabled_1404B4470(false);
        if (g_0000000141C814B8->nSecond && g_0000000141C814B8->nFirst)
            nResult = sub_0000000140580B80(&g_0000000141D26BC0, pObject, nA, nB, nullptr, nAlpha, nD);
        else
            nResult = sub_00000001405808A0(&g_0000000141D26BC0, pObject, nA, nB, nullptr, nAlpha, nD);
    }
    return nResult;
}
