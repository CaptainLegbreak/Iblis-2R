// bgs::protocol::SDKServiceOptions::New, as protoc wrote it in service_options.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/global_extensions/service_options.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::SDKServiceOptions::SharedCtor() {
  _cached_size_ = 0;
  inbound_ = false;
  outbound_ = false;
  use_client_id_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::SDKServiceOptions::SDKServiceOptions()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.SDKServiceOptions)
}

IBLIS_SHDTOR void bgs::protocol::SDKServiceOptions::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::SDKServiceOptions::~SDKServiceOptions() {
  // @@protoc_insertion_point(destructor:bgs.protocol.SDKServiceOptions)
  SharedDtor();
}

// 0x00000001412BE990
bgs::protocol::SDKServiceOptions* bgs::protocol::SDKServiceOptions::New() const {
  return new SDKServiceOptions;
}
