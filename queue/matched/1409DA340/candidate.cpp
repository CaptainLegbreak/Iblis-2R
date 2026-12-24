struct sub_00000001409DA340_Command
{
    int nType;
    int nSize;
    void* pTarget;
    void* pValue;
    int nValueA;
    int nValueB;
    int nValueC;
};

struct sub_00000001409DA340_Target
{
    unsigned char aUnknown00[4];
    unsigned char bState;
};

struct sub_00000001409DA340_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[8];
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

inline void sub_00000001409DA340_Emit(sub_00000001409DA340_Object* pObject, int nType, sub_00000001409DA340_Target* pTarget, int nValueA, int nValueB, void* pValue, int nValueC)
{
    sub_00000001409DA340_Command* pCommand = static_cast<sub_00000001409DA340_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x28, 8));
    pCommand->nType = nType;
    pCommand->nSize = 0x28;
    pCommand->pTarget = pTarget;
    pCommand->pValue = pValue;
    pCommand->nValueA = nValueA;
    pCommand->nValueB = nValueB;
    pCommand->nValueC = nValueC;
}

// 0x00000001409DA340
void sub_00000001409DA340(sub_00000001409DA340_Object* pObject, sub_00000001409DA340_Target* pTarget, int nValueA, int nValueB, void* pValue, int nValueC)
{
    if (pTarget->bState == 0)
    {
        sub_00000001409DA340_Emit(pObject, 0x37, pTarget, nValueA, nValueB, pValue, nValueC);
    }
    else if (pTarget->bState == 1)
    {
        sub_00000001409DA340_Emit(pObject, 0x3A, pTarget, nValueA, nValueB, pValue, nValueC);
    }
}
