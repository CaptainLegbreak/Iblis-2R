struct sub_0000000140900DA0_Object
{
    char _unk0x00[0x10];
    bool bEnabled;                                   // +0x10
};

int sub_00000001409E48C0();   // 0x00000001409E48C0
void sub_0000000140904230(int nValue);   // 0x0000000140904230

// 0x0000000140900DA0
bool sub_0000000140900DA0(sub_0000000140900DA0_Object* pObject)
{
    if (pObject->bEnabled && !sub_00000001409E48C0())
    {
        sub_0000000140904230(1);
    }

    return false;
}
