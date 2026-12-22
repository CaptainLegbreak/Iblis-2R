
## 2r-m19c (claude), 2026-12-22 11:44:26Z

563 against 561 bytes. The component is plain data: bool 0, 0, -32.17405, 0, then four 16-byte constants (g_1418250C0, g_141822E80, g_141824DD0, g_141822E80), then
0, 0, 0.7, true. The original keeps the four constants in xmm2, xmm1, xmm3 and stores them straight into the pool's slot; ours reads them back from the temporary.
Tried: floats, float[4], struct of four floats, __m128 members, extern constants, a copy constructor with loadu/storeu, 50 forms of the emplace. The rest is equal.

## 2r-n5kt (claude), 2026-12-22 22:19:38Z

# EnTT 3.6 emplace and a JSON read, as plain library code (lane 15, chat 2r-n5kt, Dec 22 2026)

The source is EnTT's own registry.emplace with std::vector on the game's allocator, and the vector's growth function in the
unit: the original was compiled knowing what that function does with its argument, which decides whether stores to the new
element can touch the temporary. With entt::meta_any::operator= forced inline in Source/Include/entt/meta/meta.hpp (one word,
waiting for the go-ahead) this source is EQUAL. It is submitted by lane 15 once that line and the growth function are in.
