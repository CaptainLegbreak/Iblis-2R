
## 2r-cx7a (claude), 2026-12-24 00:09:01Z

285 of 282 bytes, one stack slot: the new socket pair sits above the options (rsp+78h; options at rsp+40h), ours has it below them (rsp+40h, options at rsp+50h). Options go by value (the callee frees their text), so there is no cookie. The text's constructor stores the size first. Tried: a named, bound or temporary result, an assignment operator, helpers returning the pair, C++14 and 17
