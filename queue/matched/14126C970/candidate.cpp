// bgs::protocol::ErrorInfo::IsInitialized, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014126C970
bool bgs::protocol::ErrorInfo::IsInitialized() const {
  if ((_has_bits_[0] & 0x0000000f) != 0x0000000f) return false;

  if (has_object_address()) {
    if (!this->object_address().IsInitialized()) return false;
  }
  return true;
}
