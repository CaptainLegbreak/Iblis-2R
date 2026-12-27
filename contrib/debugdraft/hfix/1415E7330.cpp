// Written from the disassembly by a translator (chat 2d-8osc); names without a source are placeholders.

typedef void (*Fn_1415E7330)(void*, void*);
struct Object_1415E7330;
struct Object_1415E7330_1;
struct Object_1415E7330_1
{
    void* _unk0x00[2];
};
struct Object_1415E7330
{
    char _unk0x00[0x98];
    Fn_1415E7330 pA0;                       // 0x98
};

void* sub_00000001406B7CA0(void*, void*);   // 0x00000001406B7C98
// iblis: differs this caller does not show the class behind the pointer

// 0x00000001415E7330
void sub_00000001415E7330(Object_1415E7330** pArg1)
{
    Fn_1415E7330 pLocal1 = (*pArg1)->pA0;
    Object_1415E7330_1 tLocal2;
    void* pLocal3 = *(void**)sub_00000001406B7CA0(pArg1, &tLocal2);
    pLocal1(pArg1, pLocal3);
}
