// non-original: volatile callback preserves the observed snapshot load before supplying the Steam context.

struct Object_140687010{char unknown0[0x588];bool bFallback,bEnabled;};
struct SteamInterface_140687010{virtual void Slots0();};
struct SteamVtbl_140687010{void* slots[0x110/8];bool(*IsActive)(SteamInterface_140687010*);};
struct SteamContext_140687010{SteamInterface_140687010* pInterface;};
struct sub_000000014005D7A0_Api{char unknown0[0x80];SteamContext_140687010*(*volatile GetContext)(void*);};
struct sub_00000001407B6C00_ClientPtr;
extern sub_00000001407B6C00_ClientPtr g_0000000141F40E20;   // 0x0000000141F40E20
// iblis: differs the same Steam API table, with the observed context-init callback at +80.
extern char g_0000000141D32F60[]; // 0x0000000141D32F60
extern SteamContext_140687010 g_0000000141D32F70; // 0x0000000141D32F70
extern char g_0000000141EBE4B7; // 0x0000000141EBE4B7
bool sub_00000001400BD230(bool); // 0x00000001400BD230
struct Game_140683CB0;
extern Game_140683CB0* g_0000000141EF6968; // 0x0000000141EF6968
struct PanelGroup{char unknown0[0x190];Object_140687010* selected;};
struct UI{char unknown0[0xD0];PanelGroup* group;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
// 0x0000000140687010
bool sub_0000000140687010(Object_140687010* p){auto context=(*(sub_000000014005D7A0_Api**)&g_0000000141F40E20)?(*(sub_000000014005D7A0_Api**)&g_0000000141F40E20)->GetContext(g_0000000141D32F60):&g_0000000141D32F70;auto iface=context->pInterface;bool selected;if((iface&&reinterpret_cast<SteamVtbl_140687010*>(*reinterpret_cast<void**>(iface))->IsActive(iface))||!g_0000000141EBE4B7||sub_00000001400BD230(false))selected=g_0000000141EF6910->group->selected==p;else selected=reinterpret_cast<void*>(g_0000000141EF6968)==p;return p->bEnabled&&(selected||p->bFallback);}
