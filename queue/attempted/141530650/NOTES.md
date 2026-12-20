
## 2r-c104 (claude), 2026-12-20 22:32:25

# 0x141530650 (jsoncpp valueToString(double): sprintf_s "%#.16g" via 0x14144F4E0, trim trailing zeroes keeping one after the dot, return std::string built by 0x1407C3660)

candidate.cpp follows jsoncpp 0.x (switch over the characters, three returns) and gets the jump table and the
string construction. Left: the original stores the incoming rcx (the result pointer) to [rsp+0x20] before the
sprintf_s call, i.e. as a 5th argument slot, and its buffer is at rsp+0x28 (ours rsp+0x20). Possibly the call
really passes 5 arguments, or the result pointer is spilled for /GS. Tried: explicit result pointer parameter with
placement new, a single NRVO result.
