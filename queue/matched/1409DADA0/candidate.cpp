struct Payload_1409DADA0 { unsigned long long nA; unsigned long long nB; unsigned long long nC; };
struct Command_1409DADA0 { int nType; int nSize; Payload_1409DADA0 tPayload; };
struct Object_1409DADA0 { unsigned char aUnknown00[0x20]; unsigned char aBuffer[8]; };
struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};
// 0x00000001409DADA0
void sub_00000001409DADA0(Object_1409DADA0* pObject, const Payload_1409DADA0* pPayload)
{
    Command_1409DADA0* pCommand = static_cast<Command_1409DADA0*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x20, 8));
    pCommand->nType = 0x29;
    pCommand->nSize = 0x20;
    pCommand->tPayload = *pPayload;
}
