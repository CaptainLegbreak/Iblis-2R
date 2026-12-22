void sub_000000014073C300(void* p1, void* p2);   // 0x000000014073C300
void protobuf_AddDesc_item_sold_2eproto();   // 0x000000014073C420
void* sub_0000000140A69D80();   // 0x0000000140A69D80
struct Owned_140718EE0;
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

struct sub_000000014073C3E0_Object;
extern sub_000000014073C3E0_Object* g_0000000141DDCE00;   // 0x0000000141DDCE00
extern void* g_0000000141EF8408;   // 0x0000000141EF8408

// 0x000000014073C390
void sub_000000014073C390(void* p1, void* p2)
{
    sub_000000014073C300(p1, p2);
    sub_000000014073C3E0_Object* pType = g_0000000141DDCE00;
    if (!pType)
    {
        protobuf_AddDesc_item_sold_2eproto();
        pType = g_0000000141DDCE00;
    }
    void* pKey = g_0000000141EF8408;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pKey, reinterpret_cast<Owned_140718EE0*>(pType));
}
