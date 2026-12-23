// 0x000000014071A0B0  registers two generated messages' default instances by name, building them on first use.

struct Deletable_000000014071A130
{
    virtual ~Deletable_000000014071A130();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_000000014071A130* GameClientOpened_default_instance_;   // 0x0000000141DDCD38
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014071A130* g_0000000141DDCD30;   // 0x0000000141DDCD30
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* GameClientOpened_descriptor_;   // 0x0000000141EF81F8
extern void* GameClientOpened_OpeningContext_descriptor_;   // 0x0000000141EF81E8

void sub_000000014071A020(void* p1, void* p2);   // 0x000000014071A020
void protobuf_AddDesc_client_game_opened_2eproto();   // 0x000000014071A1A0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014071A0B0
void* sub_000000014071A0B0(void* p1, void* p2)
{
    sub_000000014071A020(p1, p2);
    Deletable_000000014071A130* pFirst = GameClientOpened_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_client_game_opened_2eproto();
        pFirst = GameClientOpened_default_instance_;
    }
    void* pFirstName = GameClientOpened_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_000000014071A130* pSecond = g_0000000141DDCD30;
    if (!pSecond)
    {
        protobuf_AddDesc_client_game_opened_2eproto();
        pSecond = g_0000000141DDCD30;
    }
    void* pSecondName = GameClientOpened_OpeningContext_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
