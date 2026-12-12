// Applies the object's stored mode byte, then runs its update.

struct Object
{
    unsigned char pad0[0xA88];
    unsigned char nMode;
};
void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50
void sub_000000014066CD70(Object* pObject);   // 0x000000014066CD70

// 0x000000014067BAD0
void sub_000000014067BAD0(Object* pObject)
{
    sub_000000014067BB50(pObject, pObject->nMode);
    sub_000000014066CD70(pObject);
}
