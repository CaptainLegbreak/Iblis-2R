struct sub_00000001407B2D20_Pipe;
struct sub_000000014064F460_Object
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void vA0(); virtual void vA8(); virtual void vB0(); virtual void OnStateEntered();   // 0xB8
    unsigned char aUnknown008[0x1F8];
    int nState;   // 0x200
};

void* sub_00000001405EE970();   // 0x00000001405EE970
bool sub_00000001405EF4E0(void* pRegistry, int nState);   // 0x00000001405EF4E0
sub_00000001407B2D20_Pipe* sub_0000000140142770();   // 0x0000000140142770
// iblis: differs the pipe is named here because it goes straight into sub_00000001407B2D20
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs the caller tests the value it leaves in eax (other callers use it as a count); the definition's void return drops it
void sub_00000001405EB330();   // 0x00000001405EB330
void sub_00000001406400B0(sub_000000014064F460_Object* pObject);   // 0x00000001406400B0
// iblis: differs the update takes the object in rcx (tail call); the parameterless declarations predate that
extern bool g_0000000141E076A7;   // 0x0000000141E076A7

// Enters mode 1 or 2 when the registry accepts it, drops the pending flag once the context is idle, then updates.
// 0x00000001405E8FA0
void sub_00000001405E8FA0(sub_000000014064F460_Object* pObject)
{
    if (pObject->nState == 1 || pObject->nState == 2)
    {
        void* pRegistry = sub_00000001405EE970();
        if (sub_00000001405EF4E0(pRegistry, pObject->nState))
            pObject->OnStateEntered();
    }
    if (g_0000000141E076A7 && !sub_00000001407B2D20(sub_0000000140142770()))
    {
        sub_00000001405EB330();
        g_0000000141E076A7 = false;
    }
    sub_00000001406400B0(pObject);
}
