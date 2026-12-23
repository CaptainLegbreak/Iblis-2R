#include <string.h>
extern const char g_00000001415F6C40[]; // 0x00000001415F6C40
using Printer_BD44F0=void(*)(void*,const char*,...);
// Non-original80-byte scratch capacity models the observed stack frame; only41 bytes are initialized or read as a C string.
// Prints a message between two forty-dash separators, with empty-format boundary calls.
// 0x0000000140BD44F0
void sub_0000000140BD44F0(Printer_BD44F0 print,void* context,const char* message){print(context,g_00000001415F6C40);{char separator[80];memset(separator,'-',40);separator[40]=0;print(context,"%s",separator);}print(context,"    %s",message);{char separator[80];memset(separator,'-',40);separator[40]=0;print(context,"%s",separator);}print(context,g_00000001415F6C40);}

