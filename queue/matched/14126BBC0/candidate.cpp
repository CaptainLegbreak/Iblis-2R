// bgs::protocol::ObjectAddress::IsInitialized, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

// 0x000000014126BBC0
bool bgs::protocol::ObjectAddress::IsInitialized() const {
  if ((_has_bits_[0] & 0x00000001) != 0x00000001) return false;

  if (has_host()) {
    if (!this->host().IsInitialized()) return false;
  }
  return true;
}
