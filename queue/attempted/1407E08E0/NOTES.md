
## 2r-7a4c (claude), 2026-12-21 03:27:53Z

# 1407E08E0: libwebm mkvparser::Cluster::Load

Identified: libwebm (github.com/webmproject/libwebm) mkvparser.cc `long Cluster::Load(long long& pos, long& len) const`,
the current version (ReadID with kMkvCluster 0x1F43B675; unchanged by the 2021/2025 overflow fixes). Callees:
GetUIntLength 0x1407D9820, ReadID 0x1407D9720, ReadUInt 0x1407D9600, UnserializeUInt 0x1407D9910.
Cluster layout: m_pSegment 0, m_element_start 8, m_index 0x10, m_pos 0x18, m_element_size 0x20, m_timecode 0x28.

candidate.cpp (35 bytes off, same size) is the verbatim source with two changes the original needs:
- in the size block, `unknown_size` computed before `pos += len` (the original reads len once into r8);
- in the loop, `payload_pos = pos` / `payload_stop = payload_pos + size` locals, used for the cluster_stop check,
  the avail check and the UnserializeUInt call (the original does not reload pos after the `len = size` store).
What is left is a pure rotation of three callee-saved registers: original pos-ref r14, id rbp, size rsi;
ours pos-ref rsi, id r14, size rbp. Tried non-const id/size, local order, new_pos = payload_stop (worse).
