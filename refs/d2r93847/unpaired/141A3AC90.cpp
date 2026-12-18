// Stores what 0x140A575F0 returns for the object at its +0x38.

struct sub_0000000141A3AC90_Object
{
    char _unk0x00[0x38];
    unsigned long long nField38;                     // +0x38
};

unsigned long long sub_0000000140A575F0(sub_0000000141A3AC90_Object* pObject);   // 0x0000000140A575F0

// 0x0000000141A3AC90
void sub_0000000141A3AC90(sub_0000000141A3AC90_Object* pObject)
{
    pObject->nField38 = sub_0000000140A575F0(pObject);
}
