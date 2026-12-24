// Ported by tools/clone_port.py from the verified 0x0000000140751550 (sub_0000000140751550): the same code once relocations are masked.
struct Error_140751550 { void* p0; void* p8; };
void* BadConversion_1412A5770(Error_140751550* pError);   // 0x00000001412A5770
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
[[noreturn]] void sub_0000000140751460(void* pError);   // 0x0000000140751460
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// 0x00000001412A5830
[[noreturn]] void sub_00000001412A5830()
{
    Error_140751550 error;
    sub_0000000140751460(BadConversion_1412A5770(&error));
}
