// bgs::protocol::account::v1::OptIns::New, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHCTOR void bgs::protocol::account::v1::OptIns::SharedCtor() {
  _cached_size_ = 0;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::OptIns::OptIns()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.OptIns)
}

IBLIS_SHDTOR void bgs::protocol::account::v1::OptIns::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::OptIns::~OptIns() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.OptIns)
  SharedDtor();
}

// 0x000000014117BFE0
bgs::protocol::account::v1::OptIns* bgs::protocol::account::v1::OptIns::New() const {
  return new OptIns;
}
