// When the flag at 0x141EBE4B7 is set, hands the current object's member at +0x440 on with 0.

struct CurrentTarget;

struct CurrentObject
{
    char unk0x000[0x440];       // 0x000
    CurrentTarget* pTarget;     // 0x440
};

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
CurrentObject* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_0000000140670F90(CurrentTarget* pTarget, int nValue);   // 0x0000000140670F90

// 0x0000000140D14380
void sub_0000000140D14380()
{
    if (g_0000000141EBE4B7)
    {
        CurrentObject* pObject = sub_000000014018B0C0();
        if (pObject && pObject->pTarget)
        {
            sub_0000000140670F90(pObject->pTarget, 0);
        }
    }
}
