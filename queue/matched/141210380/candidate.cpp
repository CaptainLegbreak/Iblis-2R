// bgs::protocol::account::v1::SubscriptionUpdateResponse::~SubscriptionUpdateResponse, as protoc wrote it in account_service.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
#include "bgs/low/pb/client/account_service.pb.h"
#include "google/protobuf/generated_ltcg.h"

IBLIS_SHDTOR void bgs::protocol::account::v1::SubscriptionUpdateResponse::SharedDtor() {
  if (this != default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::SubscriptionUpdateResponse::~SubscriptionUpdateResponse() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.SubscriptionUpdateResponse)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::account::v1::SubscriptionUpdateResponse::SubscriptionUpdateResponse() {}

// 0x0000000141210380 thunk vdtor:bgs::protocol::account::v1::SubscriptionUpdateResponse
