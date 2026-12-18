// True when the calling thread is the one recorded at +0xA0.

struct sub_0000000140912760_Object
{
    char _unk0x00[0xA0];
    unsigned long long nThreadId;                    // +0xA0
};

unsigned long long sub_000000014122B140();   // 0x000000014122B140

// 0x0000000140912760
bool sub_0000000140912760(sub_0000000140912760_Object* pObject)
{
    return sub_000000014122B140() == pObject->nThreadId;
}
