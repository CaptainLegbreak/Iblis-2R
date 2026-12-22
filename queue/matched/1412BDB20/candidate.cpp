// bgs::protocol::BGSServiceOptions::~BGSServiceOptions, as protoc wrote it in service_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/service_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::BGSServiceOptions::SharedDtor() {
  if (descriptor_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete descriptor_name_;
  }
  if (shard_name_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete shard_name_;
  }
  if (api_type_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete api_type_;
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::BGSServiceOptions::~BGSServiceOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.BGSServiceOptions)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::BGSServiceOptions::BGSServiceOptions() {}

// 0x00000001412BDB20 thunk vdtor:bgs::protocol::BGSServiceOptions
