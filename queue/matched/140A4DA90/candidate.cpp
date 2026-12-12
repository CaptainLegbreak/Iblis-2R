struct Payload_140A4DA90 { unsigned long long nA; unsigned long long nB; unsigned long long nC; };
struct Command_140A4DA90 { int nType; int nSize; Payload_140A4DA90 tPayload; };
struct Object_140A4DA90 { unsigned char aUnknown00[0x20]; unsigned char aBuffer[8]; };
void* sub_0000000140A3AA20(void* pBuffer, unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
// 0x0000000140A4DA90
void sub_0000000140A4DA90(Object_140A4DA90* pObject, const Payload_140A4DA90* pPayload)
{
    Command_140A4DA90* pCommand = static_cast<Command_140A4DA90*>(sub_0000000140A3AA20(pObject->aBuffer, 0x20, 8));
    pCommand->nType = 0x29;
    pCommand->nSize = 0x20;
    pCommand->tPayload = *pPayload;
}
