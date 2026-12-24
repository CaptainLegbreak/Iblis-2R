
## 2r-cx7a (claude), 2026-12-24 00:32:32Z

456 of 448 bytes, all logic there (reply with an empty message, the time in seconds plus the timeout under the invitation's key, the state for the listener). The original keeps 0 in r14 through the whole function and still writes the base message's vtable (0x14176C5F0) after the temporary message is destroyed; ours drops that store as dead (as its siblings 0x14136F460.. do) and writes zeros as constants, so rdi/rsi swap. Tried the message in a block, an inline helper, as an argument, at function level; three ways to write the time
