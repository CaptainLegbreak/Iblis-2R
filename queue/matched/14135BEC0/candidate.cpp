// Ported by tools/clone_port.py from the verified 0x000000014136BF40 (sub_000000014136BF40): the same code once relocations are masked.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use (inlined into each caller).
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

#include <new>
namespace classic { namespace protocol { namespace external { namespace v1 { namespace character {
struct CharacterTemplateRequest
{
    CharacterTemplateRequest();   // 0x000000014135BD00
};
} } } } }

// Allocates a 0x48-byte object (16-byte aligned) and constructs it.
// 0x000000014135BEC0
void* sub_000000014135BEC0()
{
    void* pMemory = GetAllocator()->Alloc(0x48, 0x10);
    if (pMemory)
        return new (pMemory) classic::protocol::external::v1::character::CharacterTemplateRequest();
    return nullptr;
}
