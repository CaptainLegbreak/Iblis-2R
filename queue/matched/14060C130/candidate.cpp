// Applies the object's stored mode byte, then runs its update.

struct Object
{
    unsigned char pad0[0xA88];
    unsigned char nMode;
};
void sub_000000014060C1B0(Object* pObject, unsigned char nMode);   // 0x000000014060C1B0
void sub_00000001405FD430(Object* pObject);   // 0x00000001405FD430

// 0x000000014060C130
void sub_000000014060C130(Object* pObject)
{
    sub_000000014060C1B0(pObject, pObject->nMode);
    sub_00000001405FD430(pObject);
}
