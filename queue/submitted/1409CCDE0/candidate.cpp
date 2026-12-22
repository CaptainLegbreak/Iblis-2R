struct D2Object1409CCDE0Strc
{
    void* p0;                           // 0x00
    char a8[8];                         // 0x08
};

void sub_00000001409CB6D0(void* p8, void* p2, void* p3, void* p4, void* p5, void* p6);   // 0x00000001409CB6D0

// 0x00000001409CCDE0
void sub_00000001409CCDE0(D2Object1409CCDE0Strc* pObject, void* p2, void* p3, void* p4, void* p5, void** pp6)
{
    void* pDropped;   // LTCG dropped this argument: the callee never reads it
    sub_00000001409CB6D0(pObject->a8, p2, pDropped, p4, p5, *pp6);
}
