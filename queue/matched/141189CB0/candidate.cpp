// bgs::protocol::account::v1::IgrId::~IgrId, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::account::v1::IgrId::SharedDtor() {
  if (has_type()) {
    clear_type();
  }
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::IgrId::~IgrId() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.IgrId)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::account::v1::IgrId::IgrId() {}

// 0x0000000141189CB0 thunk vdtor:bgs::protocol::account::v1::IgrId
