
## 2r-n5kt (claude), 2026-12-22 22:19:38Z

# EnTT 3.6 emplace and a JSON read, as plain library code (lane 15, chat 2r-n5kt, Dec 22 2026)

The source is EnTT's own registry.emplace with std::vector on the game's allocator, and the vector's growth function in the
unit: the original was compiled knowing what that function does with its argument, which decides whether stores to the new
element can touch the temporary. With entt::meta_any::operator= forced inline in Source/Include/entt/meta/meta.hpp (one word,
waiting for the go-ahead) this source is EQUAL. It is submitted by lane 15 once that line and the growth function are in.
