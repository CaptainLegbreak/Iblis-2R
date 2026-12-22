// bgs::protocol::account::v1::PlayScheduleRestriction::~PlayScheduleRestriction, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "bgs/low/pb/client/account_types.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace bgs {
namespace protocol {
namespace account {
namespace v1 {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static PlayScheduleRestriction* PlayScheduleRestriction_default_instance_;   // 0x0000000141E0F890
}  // namespace v1
}  // namespace account
}  // namespace protocol
}  // namespace bgs

IBLIS_SHDTOR void bgs::protocol::account::v1::PlayScheduleRestriction::SharedDtor() {
  if (timezone_ != &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
    delete timezone_;
  }
  if (this != PlayScheduleRestriction_default_instance_) {
  }
}

IBLIS_DTOR bgs::protocol::account::v1::PlayScheduleRestriction::~PlayScheduleRestriction() {
  // @@protoc_insertion_point(destructor:bgs.protocol.account.v1.PlayScheduleRestriction)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
bgs::protocol::account::v1::PlayScheduleRestriction::PlayScheduleRestriction() {}

// 0x0000000141180110 thunk vdtor:bgs::protocol::account::v1::PlayScheduleRestriction
