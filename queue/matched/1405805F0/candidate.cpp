// 0x00000001405805F0  loads an object when the setting allows it (switching the effect off first), then hands it to one of two loaders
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
// The verified 0x1404B4470, inlined here.
inline void SetEnabled_1404B4470(bool enabled){if(CurrentEnabled()==enabled)return;if(enabled){int mode=g_0000000141D27644;g_0000000141DEF35C=1;if(static_cast<unsigned>(mode-1)>1)g_0000000141DEF35C=0;}else g_0000000141DEF35C=0;auto slice=g_0000000141D26C48.Allocate(32,256);auto destination=slice.data;std::memcpy(destination,g_0000000141DEF340,16);std::memcpy(destination+16,g_0000000141DEF340+4,16);auto renderer=sub_00000001404B1D20();auto device=&renderer->holder->device;device->pVtbl->Upload(device,1,slice.handle,slice.offset,slice.size);}

int sub_00000001414E6E40(const char*,const char*); // 0x00000001414E6E40

struct Setting_140580780
{
    char pad00[0x88];
    const char* szValue;                    // 0x88
    char pad90[0xB4 - 0x90];
    int nValue;                             // 0xB4

    bool IsOn() const
    {
        return nValue || !sub_00000001414E6E40(szValue, "t") || !sub_00000001414E6E40(szValue, "true");
    }
};
extern Setting_140580780* g_0000000141D278F0;   // 0x0000000141D278F0
extern float g_0000000141DEF328;   // 0x0000000141DEF328

struct Object_140C24980;
int sub_0000000140C24980(Object_140C24980* pObject, int bLater);   // 0x0000000140C24980

struct Flags_140580780
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
};
extern Flags_140580780* g_0000000141C814B8;   // 0x0000000141C814B8

struct Loader_140580780;
extern Loader_140580780 g_0000000141D26BC0;   // 0x0000000141D26BC0
int sub_000000014057F430(Loader_140580780* pLoader, Object_140C24980* pObject, int nA, int nB, void* pC, unsigned char bE, int nD);   // 0x000000014057F430
// iblis: differs the flag byte is passed as 0xFF here, so it is a byte, not a bool
int sub_0000000140580310(Loader_140580780* pLoader, Object_140C24980* pObject, int nA, int nB, void* pC, unsigned char bE, int nD);   // 0x0000000140580310
// iblis: differs the flag byte is passed as 0xFF here, so it is a byte, not a bool

// 0x00000001405805F0
int sub_00000001405805F0(Object_140C24980* pObject, int nA, int nB, void* pC, int nD)
{
    if (!g_0000000141D278F0->IsOn())
        return 0;
    int nResult = 0;
    if (sub_0000000140C24980(pObject, 1.0f > g_0000000141DEF328))
    {
        SetEnabled_1404B4470(false);
        if (g_0000000141C814B8->nSecond && g_0000000141C814B8->nFirst)
            nResult = sub_000000014057F430(&g_0000000141D26BC0, pObject, nA, nB, pC, 0xFF, nD);
        else
            nResult = sub_0000000140580310(&g_0000000141D26BC0, pObject, nA, nB, pC, 0xFF, nD);
    }
    return nResult;
}
