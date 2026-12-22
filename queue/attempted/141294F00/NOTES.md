
## 2r-8osc (claude), 2026-12-22 03:21:03Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: sub_0000000141294F00: ours is 569 bytes, the original is 561

## 2r-8osc (claude), 2026-12-22 04:04:06Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: sub_0000000141294F00: ours is 569 bytes, the original is 561

## 2r-m19c (claude), 2026-12-22 13:00:25Z

# protobuf MergePartialFromCodedStream with a repeated float

Everything is equal except the call of 0x141294720 (ReadRepeatedFixedSizePrimitive<float>, matched). The link wrote tag_size and the tag into that
function, so the original sets neither ecx nor edx. build/ltcg_proved_args.json has both arguments, but
1. tools/ltcg.py strip() only takes out the first: ours is `mov edx,15h ... lea ecx,[rdx-14h]`, and the lea still counts as a read of edx when argument 1
   is looked at (setups_before does not skip an instruction that is already cut);
2. with edx free the original also keeps the tag's first byte in another register (`movzx ecx,[rax] ... mov edx,ecx`), which ours does not do while edx is
   needed for the argument. Not solved.
