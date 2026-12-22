
## 2r-m19c (claude), 2026-12-22 11:37:47Z

546 bytes against 545. Only the empty component's setup differs: the original zeroes the two vectors (24 bytes at 0x48) and the string's size with one shared
`xor eax,eax`, before it stores the string's pointer and capacity; ours stores the size as an immediate and the vectors last.
Tried: 24 orders of the string's constructor, the vectors as aggregate, with constructors, as defaults of a constructor's arguments, memset, `{}` / `= {}`;
50 forms of the emplace. The same generator gives 0x1405884F0, 0x1405819C0, 0x140834370, 0x140897A60 and 0x140603540 equal.

## 2r-n5kt (claude), 2026-12-22 22:19:38Z

# EnTT 3.6 emplace and a JSON read, as plain library code (lane 15, chat 2r-n5kt, Dec 22 2026)

The source is EnTT's own registry.emplace with std::vector on the game's allocator, and the vector's growth function in the
unit: the original was compiled knowing what that function does with its argument, which decides whether stores to the new
element can touch the temporary. With entt::meta_any::operator= forced inline in Source/Include/entt/meta/meta.hpp (one word,
waiting for the go-ahead) this source is EQUAL. It is submitted by lane 15 once that line and the growth function are in.
