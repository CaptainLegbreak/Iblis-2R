// Reports whether the lookup keyed by the object's type byte finds an entry for the given id.

void* sub_000000014006CD90(unsigned char nType, int nId);   // 0x000000014006CD90

struct Object
{
    unsigned char pad0[0x106];
    unsigned char nType;
};

// 0x000000014046B2B0
int sub_000000014046B2B0(Object* pObject, int nUnused, int nId)
{
    return sub_000000014006CD90(pObject->nType, nId) != nullptr;
}
