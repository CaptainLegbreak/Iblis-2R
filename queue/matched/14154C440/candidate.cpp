extern char g_0000000142532470[];   // 0x0000000142532470
struct Object_1412959D0;
extern Object_1412959D0 g_0000000142532458;   // 0x0000000142532458
void sub_00000001404D6D60(void* pObject);   // 0x00000001404D6D60
// iblis: differs this at-exit caller loads only rcx, so LTCG dropped the three trailing args the callee ignores here
struct Array_140064770;
void sub_0000000140064770(Array_140064770* pArray);   // 0x0000000140064770

// Destroys two static objects at exit.
// 0x000000014154C440
void sub_000000014154C440()
{
    sub_00000001404D6D60(g_0000000142532470);
    sub_0000000140064770((Array_140064770*)((char*)&g_0000000142532458));
}
