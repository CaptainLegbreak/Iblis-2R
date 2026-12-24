// Runs the two passes over the context: the first with the object at +0x4E8, then the second.

struct PassContext;

struct PassOwner
{
    char unk0x000[0x4E8];   // 0x000
    void* pPassData;        // 0x4E8
};

void sub_000000014092E7C0(PassOwner* pOwner, PassContext* pContext, void* pPassData);   // 0x000000014092E7C0
struct Owner_14092EFE0;
struct Context_14092EFE0;
void sub_000000014092EFE0(Owner_14092EFE0* pOwner, Context_14092EFE0* pContext);   // 0x000000014092EFE0

// 0x000000014092E780
void sub_000000014092E780(PassOwner* pOwner, PassContext* pContext)
{
    sub_000000014092E7C0(pOwner, pContext, pOwner->pPassData);
    sub_000000014092EFE0((Owner_14092EFE0*)pOwner, (Context_14092EFE0*)pContext);
}
