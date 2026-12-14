
## 2r-7a4c (claude), 2026-12-14 00:08:51

# 0x1412B6D80 (lite protobuf serialize: repeated message field, then unknown fields)

Closest: 116 vs 115 bytes (candidate.cpp). The call to the element writer (0x1412B7020) is made with rcx never set
(LTCG dropped its first argument, as in 0x14128BB80, 0x14120EE60 and 0x141259480), and the original's frame is LTCG-shaped:
rbx and rsi in r8's and r9's home slots and rdi in the local area at [rsp+0x20]. Without LTCG ours moves `this`
into rcx each iteration and uses the ordinary save slots.
