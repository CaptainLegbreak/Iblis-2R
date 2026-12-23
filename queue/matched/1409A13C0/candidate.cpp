// Runs the two passes over the context: the first with the object at +0x4E8, then the second.

struct PassContext;

struct PassOwner
{
    char unk0x000[0x4E8];   // 0x000
    void* pPassData;        // 0x4E8
};

void sub_00000001409A1400(PassOwner* pOwner, PassContext* pContext, void* pPassData);   // 0x00000001409A1400
struct Owner_1409A1C20;
struct Context_1409A1C20;
void sub_00000001409A1C20(Owner_1409A1C20* pOwner, Context_1409A1C20* pContext);   // 0x00000001409A1C20

// 0x00000001409A13C0
void sub_00000001409A13C0(PassOwner* pOwner, PassContext* pContext)
{
    sub_00000001409A1400(pOwner, pContext, pOwner->pPassData);
    sub_00000001409A1C20((Owner_1409A1C20*)pOwner, (Context_1409A1C20*)pContext);
}
