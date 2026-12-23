struct Payload_140A4C0D0 { unsigned long long nA; unsigned long long nB; unsigned long long nC; };
struct Command_140A4C0D0 { int nType; int nSize; Payload_140A4C0D0 tPayload; };
struct Object_140A4C0D0 { unsigned char aUnknown00[0x40]; unsigned char aBuffer[8]; };
struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};
// 0x0000000140A4C0D0
void sub_0000000140A4C0D0(Object_140A4C0D0* pObject, const Payload_140A4C0D0* pPayload)
{
    Command_140A4C0D0* pCommand = static_cast<Command_140A4C0D0*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x20, 8));
    pCommand->nType = 0x29;
    pCommand->nSize = 0x20;
    pCommand->tPayload = *pPayload;
}
