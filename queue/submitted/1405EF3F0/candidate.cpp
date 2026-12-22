// 0x00000001405EF3F0  loads an object when the setting allows it (switching the effect off first), then hands it to one of two loaders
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
// The verified 0x140522D40, inlined here.
inline void SetEnabled_140522D40(bool enabled){if(CurrentEnabled()==enabled)return;if(enabled){int mode=g_0000000141E168C4;g_0000000141EDE5C4=1;if(static_cast<unsigned>(mode-1)>1)g_0000000141EDE5C4=0;}else g_0000000141EDE5C4=0;auto slice=g_0000000141E15EC8.Allocate(32,256);auto destination=slice.data;std::memcpy(destination,g_0000000141EDE5A8,16);std::memcpy(destination+16,g_0000000141EDE5A8+4,16);auto renderer=sub_0000000140520050();auto device=&renderer->holder->device;device->pVtbl->Upload(device,1,slice.handle,slice.offset,slice.size);}



int sub_0000000141575480(const char*,const char*); // 0x0000000141575480
extern const char g_0000000141755380[];   // 0x0000000141755380

struct Setting_1405EF580
{
    char pad00[0x88];
    const char* szValue;                    // 0x88
    char pad90[0xB4 - 0x90];
    int nValue;                             // 0xB4

    bool IsOn() const
    {
        return nValue || !sub_0000000141575480(szValue, g_0000000141755380) || !sub_0000000141575480(szValue, "true");
    }
};
extern Setting_1405EF580* g_0000000141E16B70;   // 0x0000000141E16B70
// iblis: differs the setting object is typed here to read its value and flag; 0x140037260 only stores it
extern float g_0000000141EDE590;   // 0x0000000141EDE590

struct Object_140CA0490;
int sub_0000000140CA0490(Object_140CA0490* pObject, int bLater);   // 0x0000000140CA0490

struct Flags_1405EF580
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
};
extern Flags_1405EF580* g_0000000141D706C8;   // 0x0000000141D706C8

struct Loader_1405EF580;
extern Loader_1405EF580 g_0000000141E15E40;   // 0x0000000141E15E40
int sub_00000001405EE230(Loader_1405EF580* pLoader, Object_140CA0490* pObject, int nA, int nB, void* pC, unsigned char bE, int nD);   // 0x00000001405EE230
// iblis: differs the flag byte is passed as 0xFF here, so it is a byte, not a bool
int sub_00000001405EF110(Loader_1405EF580* pLoader, Object_140CA0490* pObject, int nA, int nB, void* pC, unsigned char bE, int nD);   // 0x00000001405EF110
// iblis: differs the flag byte is passed as 0xFF here, so it is a byte, not a bool

// 0x00000001405EF3F0
int sub_00000001405EF3F0(Object_140CA0490* pObject, int nA, int nB, void* pC, int nD)
{
    if (!g_0000000141E16B70->IsOn())
        return 0;
    int nResult = 0;
    if (sub_0000000140CA0490(pObject, 1.0f > g_0000000141EDE590))
    {
        SetEnabled_140522D40(false);
        if (g_0000000141D706C8->nSecond && g_0000000141D706C8->nFirst)
            nResult = sub_00000001405EE230(&g_0000000141E15E40, pObject, nA, nB, pC, 0xFF, nD);
        else
            nResult = sub_00000001405EF110(&g_0000000141E15E40, pObject, nA, nB, pC, 0xFF, nD);
    }
    return nResult;
}
