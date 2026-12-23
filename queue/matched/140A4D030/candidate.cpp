struct sub_0000000140A4D030_Command
{
    int nType;
    int nSize;
    void* pTarget;
    void* pValue;
    int nValueA;
    int nValueB;
    int nValueC;
};

struct sub_0000000140A4D030_Target
{
    unsigned char aUnknown00[4];
    unsigned char bState;
};

struct sub_0000000140A4D030_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

inline void sub_0000000140A4D030_Emit(sub_0000000140A4D030_Object* pObject, int nType, sub_0000000140A4D030_Target* pTarget, int nValueA, int nValueB, void* pValue, int nValueC)
{
    sub_0000000140A4D030_Command* pCommand = static_cast<sub_0000000140A4D030_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x28, 8));
    pCommand->nType = nType;
    pCommand->nSize = 0x28;
    pCommand->pTarget = pTarget;
    pCommand->pValue = pValue;
    pCommand->nValueA = nValueA;
    pCommand->nValueB = nValueB;
    pCommand->nValueC = nValueC;
}

// 0x0000000140A4D030
void sub_0000000140A4D030(sub_0000000140A4D030_Object* pObject, sub_0000000140A4D030_Target* pTarget, int nValueA, int nValueB, void* pValue, int nValueC)
{
    if (pTarget->bState == 0)
    {
        sub_0000000140A4D030_Emit(pObject, 0x37, pTarget, nValueA, nValueB, pValue, nValueC);
    }
    else if (pTarget->bState == 1)
    {
        sub_0000000140A4D030_Emit(pObject, 0x3A, pTarget, nValueA, nValueB, pValue, nValueC);
    }
}
