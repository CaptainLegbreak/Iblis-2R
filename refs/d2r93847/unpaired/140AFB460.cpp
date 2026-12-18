// iblis: std:c++17
struct sub_0000000140AFB460_Source
{
    char _unk0x00[0x14];
    int nValue;                                      // +0x14
};

struct sub_0000000140AFB460_Key
{
    sub_0000000140AFB460_Key(int nInitial) : nValue(nInitial)
    {
    }

    int nValue;
};

void sub_0000000140AF98C0(void* pObject, const sub_0000000140AFB460_Key& tKey);   // 0x0000000140AF98C0
bool sub_0000000140A7CA50(void* pObject);   // 0x0000000140A7CA50

// 0x0000000140AFB460
void sub_0000000140AFB460(void* pObject, sub_0000000140AFB460_Source* pSource)
{
    sub_0000000140AF98C0(pObject, sub_0000000140AFB460_Key(pSource->nValue));
    sub_0000000140A7CA50(pObject);
}
