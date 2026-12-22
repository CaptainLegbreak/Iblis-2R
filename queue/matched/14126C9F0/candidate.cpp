// bgs::protocol::FanoutTarget::~FanoutTarget, as protoc wrote it in rpc_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/rpc_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::FanoutTarget::SharedDtor() {
  if (client_id_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete client_id_;
  }
  if (key_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete key_;
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::FanoutTarget::~FanoutTarget() {
  // @@protoc_insertion_point(destructor:bgs.protocol.FanoutTarget)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::FanoutTarget::FanoutTarget() {}

// 0x000000014126C9F0 thunk vdtor:bgs::protocol::FanoutTarget
