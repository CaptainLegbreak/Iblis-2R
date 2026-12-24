// bgs::protocol::account::v1::PlayScheduleRestriction::New, as protoc wrote it in account_types.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_KEPT_EMPTY_STRING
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

IBLIS_SHCTOR void bgs::protocol::account::v1::PlayScheduleRestriction::SharedCtor() {
  ::google::protobuf::internal::GetEmptyString();
  _cached_size_ = 0;
  timezone_ = const_cast< ::google::protobuf::string*>(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR bgs::protocol::account::v1::PlayScheduleRestriction::PlayScheduleRestriction()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:bgs.protocol.account.v1.PlayScheduleRestriction)
}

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

// 0x0000000141180230
bgs::protocol::account::v1::PlayScheduleRestriction* bgs::protocol::account::v1::PlayScheduleRestriction::New() const {
  return new PlayScheduleRestriction;
}
