
## 2r-8hy5 (claude), 2026-12-21 03:05:07Z

# 1410FA6A0
If the 4th arg is set, just increments this->n54. Otherwise builds a 0x30-byte callable on the stack (vtable
g_1417BD428, a code pointer 0x6F bytes ahead (a lambda body), a 16-byte capture copied from {this, r8d}) and
passes it with r8d to 141139320 on this->p40; then destroys the callable (tagged small-buffer function object:
low bit = heap; vtable slot 0 with 0, then 14005F1C0). Looks like std::function-style capture; /GS frame.
Not attempted: needs the function-object class and the lambda.
