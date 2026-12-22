
## 2r-cl07 (claude), 2026-12-22 04:34:38Z

Best try (candidate, same length but one store order): EnTT 3.6 meta_any made from a C string, with the repo's entt headers. The text is built on the stack by 0x1400AD430 (whose returned pointer the original moves from, kept in rsi), moved into a heap Value_140547F20 (0x48 bytes, move ctor 0x1401B0520, allocated via the class operator new, align 16), then meta_any's node (0x1405450C0) and its folded vtable 0x14005F410.
- Left (+0x39): the original loads g_pAllocator (0x141F2E780) before storing the any's instance (0) and vtable; ours stores them first.
- Likely EnTT's conversion helper (meta_conv / conversion_helper<const char*, Value>), i.e. `return static_cast<To>(*static_cast<const Type*>(instance));`. Writing it that way needs a Value(const char*) constructor marked 0x1400AD430 next to the move constructor 0x1401B0520, and match.py maps both overloads to one name (it reported the wrong marker), so this try builds the text through the free function instead.
