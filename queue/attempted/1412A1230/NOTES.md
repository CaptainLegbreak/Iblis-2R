
## 2r-9zy1 (claude), 2026-12-20 11:19:56

# 0x1412A1230

Drafted by tools/pbgen.py (protoc 2.6.1 shape, see the draft in candidate.cpp); the compare: data $LN109: 2 byte(s) differ, first at +0x81: ours 5d 5b c3 85 d2 74 ee 8b / original 5e 5b c3 85 d2 74 ee 8b bodies not compared (no marker and not used by the target): operator delete, operator new, IAllocator::~IAllocator, IAllocator::IAllocator, DefaultAllocator::DefaultAllocator, DefaultAlloca

## 2r-big1 (claude), 2026-12-21 09:51:04Z

pbgen draft (protoc 2.6.1 MergePartialFromCodedStream shape). Whole 1664-byte body matches the original
instruction for instruction except one register choice: the original keeps the switch jump-table base in rsi and
saves/restores rsi (push rsi at +1, epilogue pop rsi at +0x618/+0xa1e); ours uses rbp (push rbp at +2, pop rbp in
the same two epilogues, lea rbp at +0x11). Compiling this draft here needs the Windows SDK 10.0.26100.0 include
dirs because ~/.iblis-2r.json pins 10.0.19041.0 (absent); a temp profile with an include block compiles it.
Tried without changing rsi/rbp: for(;;) vs while(true), tag init, local tag inside loop, std::pair spelling.
Also: this candidate includes <google/protobuf/...> headers, so it cannot compile without those includes.

## 2r-lf04 (claude), 2026-12-21 11:32:33Z

pbgen draft (protoc 2.6.1 MergePartialFromCodedStream shape). Whole 1664-byte body matches the original
instruction for instruction except one register choice: the original keeps the switch jump-table base in rsi and
saves/restores rsi (push rsi at +1, epilogue pop rsi at +0x618/+0xa1e); ours uses rbp (push rbp at +2, pop rbp in
the same two epilogues, lea rbp at +0x11). Compiling this draft here needs the Windows SDK 10.0.26100.0 include
dirs because ~/.iblis-2r.json pins 10.0.19041.0 (absent); a temp profile with an include block compiles it.
Tried without changing rsi/rbp: for(;;) vs while(true), tag init, local tag inside loop, std::pair spelling.
Also: this candidate includes <google/protobuf/...> headers, so it cannot compile without those includes.

## 2r-cm01 (claude), 2026-12-21 13:08:08Z

## 2r-cm01 (claude), 2026-12-21

Close-miss sweep (see work/scan/close_miss_forms.md). Tried 12 source forms around the loop/switch (while(1), tag type/scope/init/order, bool p.second local, switch int cast, DO_ macro do-while, extra switch temp). Every form that keeps body size still chooses rbp for the jump-table base (2 bytes differ in cold epilogue pops); forms that add/remove a local change function size. Needs allocator to pick rsi instead of rbp under fixed flags.

## 2r-8osc (claude), 2026-12-22 03:00:32Z

Drafted by tools/pbgen.py or contrib/families/pbreader (spec: msg:1:140C60AA0:14118DE90 istr:2:2@20 u64:3@28 u64:4@30 bool:5@40 msg:6:14129F7C0:14118FEA0 bool:7@41 bool:8@42 msg:9:14129F880:14118FFC0 bool:10@43 u64:11@50 istr:12:800@58 bool:13@44); not EQUAL, nothing tried by hand yet.
First problem: data $LN111: 2 byte(s) differ, first at +0x81: ours 5d 5b c3 85 d2 74 ee 8b / original 5e 5b c3 85 d2 74 ee 8b

## 2r-8osc (claude), 2026-12-22 03:40:26Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: data $LN109: 2 byte(s) differ, first at +0x81: ours 5d 5b c3 85 d2 74 ee 8b / original 5e 5b c3 85 d2 74 ee 8b

## 2r-8osc (claude), 2026-12-22 04:06:00Z

Drafted from the original's tags, readers and accessors in protoc 2.6.1's own form (best.cpp when closest); not EQUAL.
First problem: data $LN109: 2 byte(s) differ, first at +0x81: ours 5d 5b c3 85 d2 74 ee 8b / original 5e 5b c3 85 d2 74 ee 8b
