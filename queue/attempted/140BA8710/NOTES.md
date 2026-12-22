
## 2r-pty9 (claude), 2026-12-22 03:53:40Z

# 0x140BA8710 notes

curl's Curl_urldecode (data, string, length, ostring, olen, ctrl), written from curl 7.7x. candidate.cpp is
327 vs 331 with the whole body lining up. The only gap is the frame: retail stores the unused `data` argument
to its home slot at entry, uses a 0x40 frame with `ptr` at rsp+0x20 and saves r13/r14 inside the frame; ours
uses a 0x30 frame and saves into the free home slots. `(void)&data;` and moving hexstr/ptr to function scope
changed nothing.
