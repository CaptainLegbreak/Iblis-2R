// Forwards the pointer the object keeps at +0x00 to 0x14122AFB0 (tail call).

struct sub_000000014122B430_Object
{
    void* pValue;                                    // +0x00
};

void sub_000000014122AFB0(void* pValue);   // 0x000000014122AFB0

// 0x000000014122B430
void sub_000000014122B430(sub_000000014122B430_Object* pObject)
{
    sub_000000014122AFB0(pObject->pValue);
}
